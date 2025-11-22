#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeseries.h"

// Constants
// ---------

#define HELP "Usage: tempo SUBCOMMAND\n\
Displays information about a timeseries.\n\
\n\
SUBCOMMAND is mandatory and must take one of the following values:\n\
  describe: describes the timeseries\n\
  help: shows this message\n\
  show: list the observations of the timeseries\n\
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
           VALUE is an integer\n"

#define TOO_MANY_ARGS_ERROR_MSG "error: too many arguments to '%s' subcommand\n"

enum ERROR_CODE {
    TOO_MANY_ARGS_ERROR_CODE = 1
};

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
    timeseries_print_observations(&timeseries);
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

/**
 * Ensures no extra arguments are supplied for a recognized subcommand.
 *
 * This function validates the total number of arguments passed to the program
 * (the value of `argc`). For supported subcommands (e.g., `describe`, `help`,
 * `show`), it enforces that no additional arguments are provided beyond the
 * program name and the subcommand (i.e., more than 2 total arguments).
 *
 * Behavior:
 *  - If `nbr_args > 2`, the function writes an error message to `stderr`
 *  in the form:
 *      "error: too many arguments to '%s' subcommand\n"
 *    with `subcommand` interpolated, then immediately terminates the process
 *    via
 *    `exit(TOO_MANY_ARGS_ERROR_CODE)`.
 *  - If `nbr_args <= 2`, the function does nothing and returns normally.
 *
 * @param nbr_args   The total number of arguments received by the program
 * (typically `argc`).
 * @param subcommand The subcommand being processed (typically `argv[1]`),
 * used to
 *                   contextualize the error message.
 *
 * Side effects:
 *  - Writes to `stderr` on error.
 *  - May terminate the process via `exit(...)` if too many arguments
 *  are provided.
 *
 * Return value:
 *  - None (`void`). The function does not return on error (due to `exit`).
 *
 * Error codes:
 *  - `TOO_MANY_ARGS_ERROR_CODE` (1): too many arguments for the subcommand.
 */
void check_additional_args(const int nbr_args, const char* subcommand) {
    if (nbr_args > 2) {
        fprintf(stderr, TOO_MANY_ARGS_ERROR_MSG, subcommand);
        exit(TOO_MANY_ARGS_ERROR_CODE);
    }
}

/**
 * Checks if a subcommand does not accept additional options
 * @param subcommand  The subcommand to check
 * @return            1 if the subcommand does not accept additional options,
 * 0 otherwise
 */
int is_subcmd_without_option(const char* subcommand) {
    return strcmp(subcommand, "describe") == 0 || strcmp(subcommand, "help") ==
        0
        || strcmp(subcommand, "show") == 0;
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
        if (is_subcmd_without_option(subcommand))
            check_additional_args(argc, subcommand);
        if (strcmp(subcommand, "describe") == 0)
            run_describe();
        else if (strcmp(subcommand, "help") == 0)
            printf(HELP);
        else if (strcmp(subcommand, "show") == 0)
            run_show();
        else
            report_unrecognized_subcommand(subcommand);
        return 0;
    }
    fprintf(stderr, "error: subcommand is mandatory\n");
    return 1;
}
