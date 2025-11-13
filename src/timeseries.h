#ifndef TIMESERIES_H
#define TIMESERIES_H

#include "datetime.h"

// Constants
// ---------

// The maximum size of a timeseries
#define MAX_SIZE 1000

// Types
// -----

// A timeseries
struct Timeseries
{
  // The start datetime of the timeseries
  struct Datetime start_datetime;
  // The last datetime of the timeseries
  struct Datetime last_datetime;
  // The size of the timeseries
  unsigned int size;
  // The offsets of the observations
  int offsets[MAX_SIZE];
  // The observed values
  int values[MAX_SIZE];
};

// Functions
// ---------
void print_empty_line(int n);
/**
 * Initializes an empty timeseries
 */
void timeseries_initialize_from_stdin(struct Timeseries *timeseries);

/**
 * Deletes a timeseries
 *
 * @param timeseries  The timeseries to delete
 */
void timeseries_delete(struct Timeseries *timeseries);

/**
 * Returns the minimum value of the timeseries
 *
 * Note: If the timeseries is empty, returns INT_MAX.
 *
 * @param timeseries  The queried timeseries
 * @return            The minimum value
 */
int timeseries_min_value(const struct Timeseries *timeseries);

/**
 * Returns the maximum value of the timeseries
 *
 * Note: If the timeseries is empty, returns INT_MIN.
 *
 * @param timeseries  The queried timeseries
 * @return            The maximum value
 */
int timeseries_max_value(const struct Timeseries *timeseries);

/**
 * Returns the duration in seconds of the timeseries
 *
 * Note: If the timeseries is empty, returns 0.
 *
 * @param timeseries  The queried timeseries
 * @return            The duration
 */
unsigned int timeseries_duration(const struct Timeseries *timeseries);

/**
 * Returns the amplitude of the timeseries
 *
 * Note: If the timeseries is empty, returns 0.
 *
 * @param timeseries  The queried timeseries
 * @return            The amplitude
 */
unsigned int timeseries_amplitude(const struct Timeseries *timeseries);

/**
 * Prints the statistics of a timeseries to stdout
 *
 * @param timeseries  The timeseries to print
 */
void timeseries_print_stats(const struct Timeseries *timeseries);

/**
 * Prints the observations of a timeseries to stdout
 *
 * @param timeseries  The timeseries to print
 */
void timeseries_print_observations(const struct Timeseries *timeseries);

/**
 * Interpolates missing per-second observations between consecutive points.
 *
 * For each adjacent pair of existing observations, this function computes the
 * linear per-second value increment using `compute_value_step` and inserts the
 * missing observations between their offsets via `generate_observations`.
 *
 * Assumptions:
 * - Offsets are strictly increasing and expressed in seconds.
 * - The timeseries contains at least two observations to interpolate.
 *
 * Side effects:
 * - Mutates `timeseries` by inserting the generated observations in offset order.
 *   Existing observations are kept unchanged; size increases accordingly.
 *
 * Complexity:
 * - O(n + k), where n is the number of initial observations and k the number of
 *   generated observations.
 *
 * @param timeseries  The timeseries to update in place.
 * @param time_option The time step option string (e.g., "5s", "10m", "1h").
 */
void timeseries_interpolate_values(struct Timeseries *timeseries, char* time_option);

void report_unrecognized_subcommand_option(char *option);
char* timeseries_get_time_option_value(int argc, char *args[]);
void report_unrecognized_option_value(const char* value);

int timeseries_compute_time_step(const char* time_option);
#endif
