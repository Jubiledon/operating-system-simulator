// Student: Jubile Don-Okhuofu ID: 20571985

#include "utilities.h"
#include "logger.h"
#include "non_blocking_queue.h"
#include "blocking_queue.h"

#include <assert.h>
#include <pthread.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>

void* checked_malloc(size_t size) {
  void* result = malloc(size);
  if(!result) abort();
  return result;
}

void checked_free(void* addr) {
  assert(addr);
  free(addr);
}

void checked_pthread_create(pthread_t *thread, void *(*thread_function)(void *), void *thread_arg) {
  assert(thread);
  assert(thread_function);
  if (pthread_create(thread, NULL, thread_function, thread_arg) != 0) {
    fprintf(stderr, "Failed to create thread");
    exit(EXIT_FAILURE);
  }
}

void create_threads(
  pthread_t *threads,
  int thread_count,
  void *(*thread_function)(void *),
  void **thread_args
) {
  assert(thread_count >= 1);
  for (int i = 0; i < thread_count; i++) {
    checked_pthread_create(&threads[i], thread_function, thread_args ? thread_args[i] : NULL);
  }
}

void checked_pthread_join(pthread_t thread) {
  assert(thread);
  if (pthread_join(thread, NULL) != 0) {
    fprintf(stderr, "Failed to join thread");
    exit(EXIT_FAILURE);
  }
}

void cleanup_threads(pthread_t* threads, int thread_count){
  assert(threads);
  assert(thread_count >= 1);
	for (int i = 0; i < thread_count; i++) {
    checked_pthread_join(threads[i]);
  }
  checked_free(threads);
}

void log_message(const char *message, ...){
  char message_buffer[128];
  va_list args;
  va_start(args, message);
  vsnprintf(message_buffer, sizeof(message_buffer), message, args);
  va_end(args);
  logger_write(message_buffer);
}

pthread_t* alloc_threads(int thread_count){
  return checked_malloc(sizeof(pthread_t) * thread_count);
}

struct NonBlockingQueue* alloc_non_blocking_queue() {
  return checked_malloc(sizeof(struct NonBlockingQueue));
}

struct BlockingQueue* alloc_blocking_queue() {
  return checked_malloc(sizeof(struct BlockingQueue));
}