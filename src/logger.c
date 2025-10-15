// Student: Jubile Don-Okhuofu ID: 20571985

#include "logger.h"
#include "utilities.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

static int message_number;
static pthread_mutex_t logger_mutex;

void logger_start() {
    message_number = 0;
    pthread_mutex_init(&logger_mutex,NULL);
}

void logger_stop() {
    pthread_mutex_destroy(&logger_mutex);
}

void logger_write(char const* message) {
    pthread_mutex_lock(&logger_mutex);
    // Obtain current time
    time_t current_time = time(NULL);
    if (current_time == -1) {
        fprintf(stderr, "Failed to get the current time");
        return;
    }

    // Convert to local time
    struct tm *local_time = localtime(&current_time);
    if (!local_time) {
        fprintf(stderr, "Failed to convert to local time");
        return;
    }

    printf( "%i : %02d:%02d:%02d : %s\n", 
        message_number++, 
        local_time->tm_hour,
        local_time->tm_min,
        local_time->tm_sec,
        message);
    pthread_mutex_unlock(&logger_mutex);
}