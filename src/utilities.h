#ifndef _UTILITIES_H_
#define _UTILITIES_H_

#include <stdlib.h>
#include "logger.h"

typedef enum queueType{
    non_blocking_queue,
    blocking_queue
} queueType;

void* checked_malloc(size_t size);
void checked_free(void* addr);
void remove_node_from_queue(void* queue, void* node, queueType type);
void logger_write_with_id(char const *message, unsigned int id);
void checked_pthread_create(
    pthread_t *thread, 
    void *(*thread_function)(void *), 
    void *thread_arg);
void create_threads(
    pthread_t *threads, 
    int thread_count, 
    void *(*thread_function)(void *), 
    void **thread_args);
void checked_pthread_join(pthread_t thread);
void cleanup_threads(pthread_t* threads, int thread_count);
void log_message(const char *message, ...);
struct NonBlockingQueue* alloc_non_blocking_queue();
struct BlockingQueue* alloc_blocking_queue();
pthread_t* alloc_threads(int thread_count);
#endif
