//Made by 99Konss
// Feel free to change the code to your needs ^^

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <time.h>

void handle_sigint(int sig) {
    printf("\e[?25h\n");
    fflush(stdout);
    exit(0);
}

void run_stopwatch() {
    int elapsed_time = 0;

    printf("\e[?25l");
    fflush(stdout);

    while (1) {
        int minutes = elapsed_time / 60;
        int seconds = elapsed_time % 60;

        printf("\r[%02d:%02d]", minutes, seconds);
        fflush(stdout);
        sleep(1);
        elapsed_time++;
    }
}

void run_countdown(char *time_string) {
    int minutes = 0;
    int seconds = 0;

    if (sscanf(time_string, "%d:%d", &minutes, &seconds) != 2) {
        printf("Error: Please use MM:SS format (e.g. 9:41)\n");
        return;
    }

    int total_seconds = (minutes * 60) + seconds;

    printf("\e[?25l");
    fflush(stdout);

    while (total_seconds > 0) {
        int min = total_seconds / 60;
        int sec = total_seconds % 60;
        printf("\r[%02d:%02d]", min, sec);
        fflush(stdout);
        sleep(1);
        total_seconds--;
    }

    // When timer is done
    printf("\r[00:00]\n\nTime's up!\n");
}

void run_clock(const char *tz, const char *label) {
    if (tz != NULL && tz[0] != '\0') {
        setenv("TZ", tz, 1);
        tzset();
    }

    printf("\e[?25l");
    fflush(stdout);

    int ticks_since_sync = 0;
    int year = 0, month = 0, day = 0;
    int hours = 0, minutes = 0, seconds = 0;

    while(1) {
        if (ticks_since_sync == 0) {
            time_t now = time(NULL);
            struct tm tm_now;
            localtime_r(&now, &tm_now); // Sync it!

            year = tm_now.tm_year + 1900;
            month = tm_now.tm_mon + 1;
            day = tm_now.tm_mday;
            hours = tm_now.tm_hour;
            minutes = tm_now.tm_min;
            seconds = tm_now.tm_sec;
        }

        printf("\r%02d.%02d.%04d [%02d:%02d:\e[36m%02d\e[0m] %s", day, month, year, hours, minutes, seconds, label);
        fflush(stdout);

        sleep(1);

        seconds++;
        if (seconds >= 60) {
            seconds = 0;
            minutes++;
            
            if (minutes >= 60) {
                minutes = 0;
                hours++;

                if (hours >= 24) {
                    hours = 0;
                    ticks_since_sync = 0;
                    continue;
                }
            }
        }

        ticks_since_sync++;
        if (ticks_since_sync >= 30) {
            ticks_since_sync = 0;
        }
    }
}


int main(int argc, char *argv[]) {
    signal(SIGINT, handle_sigint);

    if (argc < 2) {
        printf("Usage:\n");
        printf("    %s start        -Start stopwatch\n",argv[0]);
        printf("    %s -c [MM:SS]   -Start countdown\n", argv[0]);
        printf("    %s -w -utc      -Show world clock -- more info with krono -wh\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "start") == 0) {
        run_stopwatch();
    } else if (strcmp(argv[1], "-c") == 0) {
        run_countdown(argv[2]);
    } else if (strcmp(argv[1], "-w") == 0) {
        if (argc < 3) {
            run_clock(NULL, "local");
        } if (strcmp(argv[2], "-utc") == 0) {
            run_clock("UTC", "UTC");
        } else if (strcmp(argv[2], "-cet") == 0) {
            run_clock("Europe/Berlin", "CET/CEST");
        } else if (strcmp(argv[2], "-est") == 0) {
            run_clock("America/New_York", "EST/EDT");
        } else if (strcmp(argv[2], "-jst") == 0) {
            run_clock("Asia/Tokyo", "JST");
        } else {
            printf("Unknown Timezone: %s\n", argv[2]);
            return 1;
        }

    } else if (strcmp(argv[1], "-h") == 0) {
        printf("Usage:\n");
        printf("    %s start        -Start stopwatch\n",argv[0]);
        printf("    %s -c [MM:SS]   -Start countdown\n", argv[0]);
        printf("    %s -w -utc      -Show world clock -- more info with krono -wh\n", argv[0]);
        return 1;
    } else if (strcmp(argv[1], "-wh") == 0) {
        printf("%s -w usage:\n", argv[0]);
        printf("%s -w -utc/-cet/-est/-jst -- the second flag determines the timzone, leave blank for local timezone\n", argv[0]);
        return 1;
    }

    else {
        printf("Invalid arguments.\n");
        printf("Try %s -h for help.\n", argv[0]);
        return 1;
    }

    return 0;
}

//Imagine telemetry code here
