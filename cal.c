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
    struct tm t = {.tm_mon = m, .tm_year = y - 1900};
    timegm(&t);  /* day 0 of next month becomes the last day of this one */
    int first = (t.tm_wday - t.tm_mday + 36) % 7;  /* weekday of the 1st */
    int hl = isatty(1) && t.tm_mon == today.tm_mon && t.tm_year == today.tm_year ? today.tm_mday : 0;
    strftime(buf, sizeof buf, "%B %Y", &t);
    printf("%*s%s\nSu Mo Tu We Th Fr Sa\n%*s", (20 - (int)strlen(buf)) / 2, "", buf, 3 * first, "");
    for (int d = 1; d <= t.tm_mday; d++)
        printf(d == hl ? "\033[7m%2d\033[0m%s" : "%2d%s", d, (first + d) % 7 && d < t.tm_mday ? " " : "\n");
}
