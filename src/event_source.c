// Student: Jubile Don-Okhuofu ID: 20571985

#include "event_source.h"
#include "utilities.h"
#include "simulator.h"

#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdatomic.h>

static pthread_t event_thread;
static atomic_int is_event_running; // Atomic flag to control the thread
static useconds_t event_interval;

void *event_source_routine(void *arg) {
    while (atomic_load(&is_event_running)) {
        simulator_event();
        usleep(event_interval);
    }
    return NULL;
}

void event_source_start(useconds_t interval) {
    event_interval = interval; 
    atomic_store(&is_event_running, 1); // Set the running flag
    checked_pthread_create(&event_thread, event_source_routine, NULL);
}

void event_source_stop() {
    atomic_store(&is_event_running, 0); // Clear the running flag
    checked_pthread_join(event_thread);
}

