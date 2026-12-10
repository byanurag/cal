/*
 * cal - a minimal terminal calendar
 *
 *   cal            show this month
 *   cal 3          show March of this year
 *   cal 3 2027     show March 2027
 *   cal date       show today's date
 *   cal help       show the commands
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define CALENDAR_WIDTH 20   /* the width of "Su Mo Tu We Th Fr Sa" */
#define MAX_YEAR 9999

/* Terminals don't print these. They read them as "swap colors" and "reset". */
#define HIGHLIGHT_ON  "\033[7m"
#define HIGHLIGHT_OFF "\033[0m"

/* Months go from 1 to 12 in this program, but arrays start at 0.
 * Slot 0 is filled with a dummy value so that month_names[3] is March. */
const char *month_names[] = {
    "", "January", "February", "March", "April", "May", "June", "July",
    "August", "September", "October", "November", "December"
};

const char *weekday_names[] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

/* Every 4th year is a leap year, except centuries, except every 4th century.
 * So 2024 and 2000 are leap years, but 1900 is not. */
int is_leap_year(int year)
{
    if (year % 400 == 0) return 1;
    if (year % 100 == 0) return 0;
    return year % 4 == 0;
}

int days_in_month(int month, int year)
{
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return days[month];
}

/* Which weekday is the 1st of this month? 0 = Sunday ... 6 = Saturday.
 *
 * January 1 of year 1 was a Monday (1). We count every day from then until
 * our month starts. Weekdays repeat every 7 days, so the remainder after
 * dividing by 7 is the weekday. */
int first_weekday(int month, int year)
{
    int days = 1;

    for (int y = 1; y < year; y++) {
        days += is_leap_year(y) ? 366 : 365;
    }
    for (int m = 1; m < month; m++) {
        days += days_in_month(m, year);
    }
    return days % 7;
}

void print_month(int month, int year, struct tm today)
{
    /* struct tm counts months from 0 and years from 1900. */
    int is_this_month = (month == today.tm_mon + 1 && year == today.tm_year + 1900);

    /* Only highlight on a real terminal, not in "cal > file.txt". */
    int can_highlight = isatty(STDOUT_FILENO);

    /* Center the title. "%*s" prints an empty string padded to a given width. */
    char title[32];
    snprintf(title, sizeof(title), "%s %d", month_names[month], year);
    int padding = (CALENDAR_WIDTH - (int)strlen(title)) / 2;
    printf("%*s%s\n", padding, "", title);

    printf("Su Mo Tu We Th Fr Sa\n");

    /* Leave empty space until the weekday of the 1st. */
    int weekday = first_weekday(month, year);
    for (int i = 0; i < weekday; i++) {
        printf("   ");
    }

    int last_day = days_in_month(month, year);
    for (int day = 1; day <= last_day; day++) {
        if (is_this_month && day == today.tm_mday && can_highlight) {
            printf(HIGHLIGHT_ON "%2d" HIGHLIGHT_OFF, day);
        } else {
            printf("%2d", day);
        }

        /* End the line after Saturday, or after the last day. */
        if (weekday == 6 || day == last_day) {
            printf("\n");
        } else {
            printf(" ");
        }
        weekday = (weekday + 1) % 7;   /* after 6 (Saturday) go back to 0 */
    }
}

void print_date(struct tm today)
{
    printf("%s, %d %s %d\n",
           weekday_names[today.tm_wday],
           today.tm_mday,
           month_names[today.tm_mon + 1],
           today.tm_year + 1900);
}

void print_help(void)
{
    printf("cal            show this month\n");
    printf("cal 3          show March of this year\n");
    printf("cal 3 2027     show March 2027\n");
    printf("cal date       show today's date\n");
    printf("cal help       show this help\n");
}

/* Turn text like "12" into the number 12.
 * Returns -1 if it isn't a whole number between 1 and max. */
int read_number(const char *text, int max)
{
    char *end;
    long number = strtol(text, &end, 10);

    /* strtol stops at the first character that isn't part of a number and
     * points "end" at it. If that isn't the end of the text, as in "3abc",
     * the input is not a clean number. */
    if (*end != '\0' || number < 1 || number > max) {
        return -1;
    }
    return (int)number;
}

/* argc is how many words were typed, and argv holds them.
 * For "cal 3 2027": argc is 3, argv[1] is "3" and argv[2] is "2027". */
int main(int argc, char *argv[])
{
    time_t now = time(NULL);             /* seconds since 1 January 1970 */
    struct tm today = *localtime(&now);  /* split into day, month, year... */

    if (argc == 2 && strcmp(argv[1], "date") == 0) {
        print_date(today);
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "help") == 0) {
        print_help();
        return 0;
    }
    if (argc > 3) {
        printf("Too many arguments.\n\n");
        print_help();
        return 1;
    }

    /* Start with this month, then replace it with what the user asked for. */
    int month = today.tm_mon + 1;
    int year = today.tm_year + 1900;

    if (argc >= 2) {
        month = read_number(argv[1], 12);
    }
    if (argc == 3) {
        year = read_number(argv[2], MAX_YEAR);
    }

    if (month == -1) {
        printf("Unknown command or month: %s (months are 1 to 12)\n\n", argv[1]);
        print_help();
        return 1;
    }
    if (year == -1) {
        printf("Unknown year: %s (years are 1 to %d)\n\n", argv[2], MAX_YEAR);
        print_help();
        return 1;
    }

    print_month(month, year, today);
    return 0;
}
