/**
 * List of available states.
 */
enum state {
    ALARM,
    CLOCK,
    FACTORY_RESET,
    SHOW_DATE,
    SHOW_ENV,
    TIMER
};


/**
 * Individual implementation of states.
 */

enum state state_clock(int* hour, int *minutes);
enum state state_factory_reset(int *hour, int *minutes);
enum state state_alarm(int *hour, int *minutes);
enum state state_show_date(int *hour, int *minutes);
enum state state_show_env(int *hour, int *minutes);
enum state state_timer(int *hour, int *minutes);