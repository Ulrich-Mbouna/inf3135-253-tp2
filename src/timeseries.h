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
struct Timeseries {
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
void timeseries_initialize_from_stdin(struct Timeseries* timeseries);

/**
 * Deletes a timeseries
 *
 * @param timeseries  The timeseries to delete
 */
void timeseries_delete(struct Timeseries* timeseries);

/**
 * Returns the minimum value of the timeseries
 *
 * Note: If the timeseries is empty, returns INT_MAX.
 *
 * @param timeseries  The queried timeseries
 * @return            The minimum value
 */
int timeseries_min_value(const struct Timeseries* timeseries);

/**
 * Returns the maximum value of the timeseries
 *
 * Note: If the timeseries is empty, returns INT_MIN.
 *
 * @param timeseries  The queried timeseries
 * @return            The maximum value
 */
int timeseries_max_value(const struct Timeseries* timeseries);

/**
 * Returns the duration in seconds of the timeseries
 *
 * Note: If the timeseries is empty, returns 0.
 *
 * @param timeseries  The queried timeseries
 * @return            The duration
 */
unsigned int timeseries_duration(const struct Timeseries* timeseries);

/**
 * Returns the amplitude of the timeseries
 *
 * Note: If the timeseries is empty, returns 0.
 *
 * @param timeseries  The queried timeseries
 * @return            The amplitude
 */
unsigned int timeseries_amplitude(const struct Timeseries* timeseries);

/**
 * Prints the statistics of a timeseries to stdout
 *
 * @param timeseries  The timeseries to print
 */
void timeseries_print_stats(const struct Timeseries* timeseries);

/**
 * Prints the observations of a timeseries to stdout
 *
 * @param timeseries  The timeseries to print
 * @param time_step   The time step between printed observations
 */
void timeseries_print_observations(const struct Timeseries* timeseries,
                                   size_t time_step);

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
 * @param time_step  The time step between generated observations in seconds.
 */
void timeseries_interpolate_values(struct Timeseries* timeseries,
                                   size_t time_step);

void report_unrecognized_subcommand_option(char* option);
/**
 * Parses command-line arguments to extract the time option value.
 *
 * The function processes the provided `argc` and `argv` to identify and
 * validate the time option specified by the user. It expects the time option
 * to be provided as a positional argument following any recognized flags.
 *
 * Recognized flags:
 * - `-s` or `--step`: Indicates that the next argument is the time option.
 *
 * If the arguments are invalid or if an unrecognized option is encountered,
 * the function reports an error and exits.
 *
 * @param argc  The number of command-line arguments
 * @param argv  The array of command-line argument strings
 * @return      The extracted time option value as a string, or NULL if not found
 * @exception   Exits the program if arguments are invalid or unrecognized options are found
 */
char* timeseries_get_time_option_value(int argc, char* argv[]);

/**
 * Reports an error for an unrecognized option value and exits.
 *
 * The function prints an error message to stderr indicating the unrecognized
 * option value, frees any allocated resources if necessary, and terminates
 * the program with a non-zero exit code.
 * @param value  The unrecognized option value
 */
void report_unrecognized_option_value(const char* value);

/**
 * Computes the time step in seconds from a time option string.
 *
 * The time option string should consist of an integer followed by a unit:
 * 's' for seconds, 'm' for minutes, or 'h' for hours.
 *
 * Examples:
 * - "10s" -> 10 seconds
 * - "5m"  -> 300 seconds
 * - "2h"  -> 7200 seconds
 *
 * If the unit is unrecognized, the function reports an error and exits.
 *
 * @param time_option  The time option string to parse
 * @return             The computed time step in seconds
 * @exception         Exits the program if the option value is unrecognized
 */
size_t timeseries_compute_time_step(const char* time_option);

/**
 * Prints a single observation of a timeseries to stdout
 *
 * @param timeseries  The timeseries to print
 * @param i           The index of the observation to print
 */
void timeseries_print_observation(const struct Timeseries* timeseries,
                                  size_t i);
#endif
