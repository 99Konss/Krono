//Made by 99Konss
// Feel free to change the code to your needs ^^

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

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

int main(int argc, char *argv[]) {
    signal(SIGINT, handle_sigint);

    if (argc < 2) {
        printf("Usage:\n");
        printf("    %s start        -Start stopwatch\n",argv[0]);
        printf("    %s -c [MM:SS]   -Start countdown\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "start") == 0) {
        run_stopwatch();
    } else if (strcmp(argv[1], "-c") == 0) {
        run_countdown(argv[2]);
    } // else if help

    else {
        printf("Invalid arguments.\n");
        printf("Try %s -h for help.\n", argv[0]);
        return 1;
    }

    return 0;
}

//Imagine telemetry code here xD
