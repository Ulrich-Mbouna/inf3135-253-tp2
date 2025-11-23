#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeseries.h"

// Constants
// ---------

#define HELP "Usage: tempo SUBCOMMAND [[-s|--step] Nsmh]\n\
Displays information about a timeseries.\n\
\n\
SUBCOMMAND is mandatory and must take one of the following values:\n\
  describe: describes the timeseries\n\
  help: shows this message\n\
  show: list the observations of the timeseries\n\
  interpolate: list the observations of the timeseries and interpolate \n\
  missing values between observations. By default, interpolation is linear\n\
  and time-weighted is set to 1; value-weighted is calculated between\n\
  observations.\n\
\n\
A timeseries is a text stream that must satisfy the following syntax:\n\
\n\
  1. The first line must contain a valid reference datetime with format\n\
       YYYY-mm-DDTHH:MM:SS\n\
     where YYYY are the 4 digits for the year,\n\
           mm are the 2 digits for the month,\n\
           DD are the 2 digits for the day,\n\
           HH are the 2 digits for the hour,\n\
           MM are the 2 digits for the minutes and\n\
           SS are the 2 digits for the seconds\n\
  2. Each of the remaining line must contain an observation, given with the\n\
     format\n\
       OFFSET VALUE\n\
     where OFFSET is a positive integer indicating the number of seconds offset\n\
                  with respect to the reference datetime and\n\
           VALUE is an integer\n\
\n\
It's possible to pass options to the 'interpolate' subcommand in order to \n\
control the time step :\n\
  -s, --step TIME_OPTION : sets the time step for printing observations after\n\
      interpolation. TIME_OPTION must be a string formed by an integer followed\n\
      by a unit N[smh], where the unit N is a strict positive integer and the \n\
      unit is 's' for seconds, 'm' for minutes or 'h' forhours. For example, \n\
      '10s' means a time step of 10 seconds, '5m' means a time step of \n\
      5 minutes  and '2h' means a time step of 2 hours.\n"

#define DEFAULT_TIME_STEP 1
// Help functions
// --------------

/**
 * Runs the 'describe' subcommand
 */
void run_describe(void) {
  struct Timeseries timeseries;
  timeseries_initialize_from_stdin(&timeseries);
  timeseries_print_stats(&timeseries);
  timeseries_delete(&timeseries);
}

/**
 * Runs the 'show' subcommand
 */
void run_show(void) {
  struct Timeseries timeseries;
  timeseries_initialize_from_stdin(&timeseries);
  timeseries_print_observations(&timeseries, DEFAULT_TIME_STEP);
  timeseries_delete(&timeseries);
}

/**
 * Runs the 'interpolate' subcommand
 */
void run_interpolate(const char* time_option) {
  struct Timeseries timeseries;
  size_t time_step;
  timeseries_initialize_from_stdin(&timeseries);
  if (time_option != NULL)
    time_step = timeseries_compute_time_step(time_option);
  else
    time_step = 1;
  timeseries_interpolate_values(&timeseries, time_step);
  timeseries_print_observations(&timeseries, time_step);
  timeseries_delete(&timeseries);
}

/**
 * Reports that an unrecognized subcommand has been provided
 *
 * @param subcommand  The provided subcommand
 */
void report_unrecognized_subcommand(const char* subcommand) {
  fprintf(stderr, "error: unrecognized subcommand '%s'", subcommand);
  exit(1);
}

// Main
// ----

/**
 * Main function
 *
 * @param argc  The number of parsed arguments
 * @param argv  The arguments
 * @return      0 if usage is normal, 1 otherwise
 */
int main(int argc, char* argv[]) {
  if (argc >= 2) {
    const char* subcommand = argv[1];
    if (strcmp(subcommand, "describe") == 0)
      run_describe();
    else if (strcmp(subcommand, "help") == 0)
      printf(HELP);
    else if (strcmp(subcommand, "show") == 0)
      run_show();
    else if (strcmp(subcommand, "interpolate") == 0) {
      const char* time_option = timeseries_get_time_option_value(argc, argv);
      run_interpolate(time_option);
    } else
      report_unrecognized_subcommand(subcommand);
    return 0;
  }
  fprintf(stderr, "error: subcommand is mandatory\n");
  return 1;
}
