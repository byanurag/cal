/* cal - a minimal terminal calendar: cal [month [year]] | cal date | cal help */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    struct tm today = *localtime(&(time_t){time(NULL)});
    char buf[32], *e1 = "", *e2 = "";

    if (argc == 2 && !strcmp(argv[1], "date")) {
        strftime(buf, sizeof buf, "%A, %-d %B %Y", &today);
        return puts(buf) < 0;
    }
    long m = argc > 1 ? strtol(argv[1], &e1, 10) : today.tm_mon + 1;
    long y = argc > 2 ? strtol(argv[2], &e2, 10) : today.tm_year + 1900;
    if (argc > 3 || *e1 || *e2 || m < 1 || m > 12 || y < 1 || y > 9999) {
        puts("usage: cal [month [year]] | cal date | cal help");
        return argc != 2 || strcmp(argv[1], "help");
    }
    struct tm tm = {.tm_mday = 1, .tm_mon = m - 1, .tm_year = y - 1900};
    timegm(&tm);  /* fills in tm_wday, the weekday of the 1st */
    int leap = y % 4 == 0 && (y % 100 || y % 400 == 0);
    int days = m == 2 ? 28 + leap : 31 - (m == 4 || m == 6 || m == 9 || m == 11);
    int hl = isatty(1) && m == today.tm_mon + 1 && y == today.tm_year + 1900;
    strftime(buf, sizeof buf, "%B %Y", &tm);
    printf("%*s%s\nSu Mo Tu We Th Fr Sa\n%*s", (20 - (int)strlen(buf)) / 2, "", buf, 3 * tm.tm_wday, "");
    for (int d = 1; d <= days; d++)
        printf(hl && d == today.tm_mday ? "\033[7m%2d\033[0m%s" : "%2d%s", d, (tm.tm_wday + d) % 7 && d < days ? " " : "\n");
}
