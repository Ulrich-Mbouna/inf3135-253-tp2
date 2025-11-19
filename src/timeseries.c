#include "timeseries.h"

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "datetime.h"

// Constants
// ---------

// The maximum length of a read line
#define LINE_MAX_LENGTH 100

// Help functions
// --------------
extern char* strdup(const char*);
/**
 * Set the start datetime of the timeseries from stdin
 *
 * @param timeseries  The timeseries to set
 */
void timeseries_set_start_datetime_from_stdin(struct Timeseries* timeseries) {
  char line[LINE_MAX_LENGTH];
  fgets(line, LINE_MAX_LENGTH, stdin);
  int y, m, d, h, min, s;
  if (sscanf(line, "%4d-%2d-%2dT%2d:%2d:%2d", &y, &m, &d, &h, &min, &s) == 6)
    datetime_initialize(&timeseries->start_datetime, y, m, d, h, min, s);
  else {
    fprintf(stderr,
            "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)");
    exit(2);
  }
}

/**
 * Returns the index of an offset in a given timeseries
 *
 * If the offset does not belong to the timerseries, returns -1.
 *
 * @param timeseries  The timeseries to update
 * @param offset      The searched offset
 * @return            The index of the offset or -1
 */
int timeseries_offset_index(const struct Timeseries* timeseries,
                            const int offset) {
  size_t i = 0;
  while (i < timeseries->size) {
    if (offset == timeseries->offsets[i])
      return (int)i;
    else if (offset < timeseries->offsets[i])
      return -1;
    ++i;
  }
  return -1;
}

/**
 * Adds an observation to a timeseries
 *
 * If the timeseries already has an observation with the same offset, the
 * associated values is overwritten.
 *
 * @param timeseries  The timeseries to update
 * @param offset      The offset of the observation
 * @param value       The value of the observation
 */
void timeseries_add_observation(struct Timeseries* timeseries, const int offset,
                                const int value) {
  const int idx = timeseries_offset_index(timeseries, offset);
  size_t i;
  if (idx == -1) {
    i = timeseries->size;
    while (i > 0 && offset < timeseries->offsets[i - 1]) {
      timeseries->offsets[i] = timeseries->offsets[i - 1];
      timeseries->values[i] = timeseries->values[i - 1];
      --i;
    }
    ++timeseries->size;
  } else {
    i = (size_t)idx;
  }
  timeseries->offsets[i] = offset;
  timeseries->values[i] = value;
}

/**
 * Set the observations of the timeseries from stdin
 *
 * @param timeseries  The timeseries to set
 */
void timeseries_set_observations_from_stdin(struct Timeseries* timeseries) {
  char line[LINE_MAX_LENGTH];
  while (fgets(line, LINE_MAX_LENGTH, stdin) != NULL) {
    line[strcspn(line, "\n")] = '\0';
    int offset, value;
    char trailing;
    const int num_fields = sscanf(line, "%d %d%c", &offset, &value, &trailing);
    if (num_fields != 2) {
      fprintf(stderr, "error: invalid observation format (%s)", line);
      exit(2);
    } else if (offset < 0) {
      fprintf(stderr, "error: invalid offset (%s)", line);
      exit(2);
    } else {
      timeseries_add_observation(timeseries, offset, value);
    }
  }
}

/**
 * Set the last datetime of the timeseries
 *
 * @param timeseries  The timeseries to set
 */
void timeseries_set_last_datetime(struct Timeseries* timeseries) {
  int max_offset = 0;
  for (size_t i = 0; i < timeseries->size; ++i)
    max_offset = timeseries->offsets[i] > max_offset
                   ? timeseries->offsets[i]
                   : max_offset;
  timeseries->last_datetime = datetime_copy(&timeseries->start_datetime);
  datetime_add_seconds(&timeseries->last_datetime, max_offset);
}

/**
 * Computes the linear value step between two observations in a timeseries.
 *
 * For the pair of observations at indices `start` and `start + 1`, this function
 * calculates the per-second increment in value needed to linearly interpolate
 * between the two known values over the time interval defined by their offsets.
 *
 * Assumptions:
 * - `start` is a valid index such that `start + 1 < timeseries->size`.
 * - Offsets are expressed in seconds and are strictly increasing.
 *
 * @param timeseries  The timeseries containing the observations.
 * @param start       Index of the first known observation in the pair.
 * @return            The computed per-second value step for interpolation.
 */
int compute_value_step(const struct Timeseries* timeseries, const int start) {
  const int offset_a = timeseries->offsets[start];
  const int value_a = timeseries->values[start];
  const int offset_b = timeseries->offsets[start + 1];
  const int value_b = timeseries->values[start + 1];

  return (value_b - value_a) / (offset_b - offset_a);
}

/**
 * Generates interpolated observations between two existing observations.
 *
 * For the pair of observations at indices `start` and `start + 1`,
 * this function inserts intermediate observations for each missing
 * second after the first offset, with values progressing linearly
 * using the provided per-second `value_step`.
 *
 * Assumptions:
 * - `start` is a valid index such that `start + 1 < timeseries->size`.
 * - `value_step` is the per-second increment between the two known values
 *   (e.g., computed by `compute_value_step`).
 * - Offsets are expressed in seconds and are strictly increasing.
 *
 * Side effects:
 * - Calls `timeseries_add_observation` to insert the generated points into
 *   `timeseries` in offset order.
 *
 * @param timeseries  The timeseries to update.
 * @param start       Index of the first known observation in the pair.
 * @param value_step  Linear increment per second for the value.
 * @param time_step   The time step between generated observations in seconds.
 * @return            The number of observations generated and inserted.
 */
int generate_observations(struct Timeseries* timeseries, const int start,
                          const int value_step, const int time_step) {
  const int first_offset = timeseries->offsets[start];
  const int first_value = timeseries->values[start];
  const int next_offset = timeseries->offsets[start + 1];
  int nbr_generated = 0;

  const int start_multiple = ((first_offset / time_step) + 1) * time_step;
  for (int offset = start_multiple; offset < next_offset; offset += time_step) {
    const int delta = offset - first_offset;
    const int value = first_value + delta * value_step;
    timeseries_add_observation(timeseries, offset, value);
    nbr_generated++;
  }
  return nbr_generated;
}

// Functions
// ---------

void timeseries_initialize_from_stdin(struct Timeseries* timeseries) {
  timeseries->size = 0;
  timeseries_set_start_datetime_from_stdin(timeseries);
  timeseries_set_observations_from_stdin(timeseries);
  timeseries_set_last_datetime(timeseries);
}

void timeseries_delete(struct Timeseries* timeseries) {
  datetime_delete(&timeseries->start_datetime);
  datetime_delete(&timeseries->last_datetime);
}

int timeseries_min_value(const struct Timeseries* timeseries) {
  int m = INT_MAX;
  for (size_t i = 0; i < timeseries->size; ++i)
    m = timeseries->values[i] < m ? timeseries->values[i] : m;
  return m;
}

int timeseries_max_value(const struct Timeseries* timeseries) {
  int m = INT_MIN;
  for (size_t i = 0; i < timeseries->size; ++i)
    m = timeseries->values[i] > m ? timeseries->values[i] : m;
  return m;
}

unsigned int timeseries_duration(const struct Timeseries* timeseries) {
  return (unsigned int)datetime_diff(&timeseries->start_datetime,
                                     &timeseries->last_datetime);
}

unsigned int timeseries_amplitude(const struct Timeseries* timeseries) {
  return timeseries->size == 0
           ? 0
           : (unsigned int)(timeseries_max_value(timeseries) -
             timeseries_min_value(timeseries));
}

void timeseries_print_stats(const struct Timeseries* timeseries) {
  printf("Domain: [%s, %s]\n",
         datetime_to_rfc3339_string(&timeseries->start_datetime),
         datetime_to_rfc3339_string(&timeseries->last_datetime));
  if (timeseries->size == 0)
    printf("Codomain: none\n");
  else
    printf("Codomain: [%d, %d]\n", timeseries_min_value(timeseries),
           timeseries_max_value(timeseries));
  printf("Size: %d\n", timeseries->size);
  printf("Duration: %d\n", timeseries_duration(timeseries));
  printf("Amplitude: %d\n", timeseries_amplitude(timeseries));
}

void timeseries_print_observation(const struct Timeseries* timeseries,
                                  const size_t i) {
  struct Datetime datetime = datetime_copy(&timeseries->start_datetime);
  datetime_add_seconds(&datetime, timeseries->offsets[i]);
  printf("%s %d\n", datetime_to_rfc3339_string(&datetime),
         timeseries->values[i]);
  datetime_delete(&datetime);
}

void timeseries_print_observations(const struct Timeseries* timeseries,
                                   const size_t time_step) {
  for (size_t i = 0; i < timeseries->size; ++i) {
    if ((timeseries->offsets[i] % (int)time_step) == 0) {
      timeseries_print_observation(timeseries, i);
    }
  }
}

void timeseries_interpolate_values(struct Timeseries* timeseries,
                                   const size_t time_step) {
  int value_step = 0;
  int nbr_obs_generated = 0;
  int j = 0;
  const unsigned int nbr_observations = timeseries->size;
  if (nbr_observations == 0)
    return;

  for (size_t i = 1; i <= nbr_observations - 1; ++i) {
    value_step = compute_value_step(timeseries, j);
    nbr_obs_generated = generate_observations(timeseries, j, value_step,
                                              (int)time_step);
    j += nbr_obs_generated + 1;
  }
}

void report_unrecognized_subcommand_option(char* option) {
  fprintf(stderr, "error: unrecognized subcommand option '%s'\n", option);
  free(option);
  exit(1);
}

char* timeseries_get_time_option_value(const int argc, char* argv[]) {
  int nbr_arguments = argc - 1;
  char** arguments = argv;
  int time_step = 0;
  char c;
  if (nbr_arguments - 1 <= 0)
    return NULL;
  char* option = strdup(*(++arguments + 1));
  while (--nbr_arguments > 0 && (*++arguments)[0] == '-' && !time_step)
    while (((c = *++arguments[0])) && !time_step)
      switch (c) {
      case '-':
        if (strcmp(*arguments, "-step") != 0)
          report_unrecognized_subcommand_option(option);
        else
          time_step = 1;
        break;
      case 's':
        time_step = 1;
        break;
      default:
        nbr_arguments = 0;
      }
  if (nbr_arguments == 0 && time_step == 1)
    report_unrecognized_option_value(" ");
  else if (nbr_arguments != 1)
    report_unrecognized_subcommand_option(option);
  free(option);
  return *arguments;
}

void report_unrecognized_option_value(const char* value) {
  fprintf(stderr, "error: unrecognized option value '%s' for -s/--step\n",
          value);
  exit(1);
}

size_t timeseries_compute_time_step(const char* time_option) {
  size_t time_step = 1;
  char* time_step_unit;
  const long int time_step_value = strtol(time_option, &time_step_unit,
                                          10);
  if (time_step_value <= 0)
    report_unrecognized_option_value(time_option);

  switch (*time_step_unit) {
  case 's':
    time_step = (size_t)time_step_value;
    break;
  case 'm':
    time_step = (size_t)time_step_value * 60;
    break;
  case 'h':
    time_step = (size_t)time_step_value * 3600;
    break;
  default:
    report_unrecognized_option_value(time_option);
  }

  return time_step;
}
