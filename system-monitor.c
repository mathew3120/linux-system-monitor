#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ncurses.h>

/*
    Calculate CPU usage by comparing two snapshots of /proc/stat.
*/
float read_cpu()
{
    FILE *fp;
    long u1, n1, s1, i1;
    long u2, n2, s2, i2;

    fp = fopen("/proc/stat", "r");
    fscanf(fp, "cpu %ld %ld %ld %ld", &u1, &n1, &s1, &i1);
    fclose(fp);

    usleep(200000);

    fp = fopen("/proc/stat", "r");
    fscanf(fp, "cpu %ld %ld %ld %ld", &u2, &n2, &s2, &i2);
    fclose(fp);

    long total_before = u1 + n1 + s1 + i1;
    long total_after  = u2 + n2 + s2 + i2;
    long total_diff   = total_after - total_before;
    long idle_diff    = i2 - i1;

    float usage = 100.0f * (1.0f - ((float) idle_diff / total_diff));
    return usage;
}

/*
    Read total and available RAM from /proc/meminfo
    and convert into a percentage usage value.
*/
float read_memory()
{
    FILE *fp;
    long total = 0, available = 0;
    char key[64];

    fp = fopen("/proc/meminfo", "r");

    while (fscanf(fp, "%63s %ld kB", key, &total) != EOF)
        if (strcmp(key, "MemTotal:") == 0)
            break;

    rewind(fp);

    while (fscanf(fp, "%63s %ld kB", key, &available) != EOF)
        if (strcmp(key, "MemAvailable:") == 0)
            break;

    fclose(fp);

    float used_percent = 100.0f * (1.0f - ((float) available / total));
    return used_percent;
}

/*
    Retrieve system uptime from /proc/uptime
*/
float read_uptime()
{
    FILE *fp = fopen("/proc/uptime", "r");
    float uptime = 0.0f;

    fscanf(fp, "%f", &uptime);
    fclose(fp);

    return uptime;
}

/*
    Main loop responsible for drawing the dashboard.
*/
int main()
{
    initscr();
    curs_set(0);
    noecho();

    for (;;)
    {
        float cpu     = read_cpu();
        float memory  = read_memory();
        float uptime  = read_uptime();

        clear();

        mvprintw(1, 1, "Mathew's Linux System Monitor");
        mvprintw(3, 1, "CPU Usage   : %.2f%%", cpu);
        mvprintw(4, 1, "Memory Usage: %.2f%%", memory);
        mvprintw(5, 1, "Uptime      : %.2f seconds", uptime);
        mvprintw(7, 1, "Press Ctrl+C to exit.");

        refresh();
        sleep(1);
    }

    endwin();
    return 0;
}
