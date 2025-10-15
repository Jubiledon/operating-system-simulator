#ifndef _BLOCKING_QUEUE_H_
#define _BLOCKING_QUEUE_H_

#include "list.h"
#include <pthread.h>

typedef struct BlockingQueue {
  struct BlockingQueue* pred;
  struct BlockingQueue* succ;
  unsigned int value;
  volatile int is_blocking_queue_terminate_called;
  int is_blocked;
  pthread_mutex_t queue_lock;
  pthread_mutex_t queue_empty_lock;
} BlockingQueueT;

void blocking_queue_create(BlockingQueueT* queue);
void blocking_queue_destroy(BlockingQueueT* queue);

void blocking_queue_push(BlockingQueueT* queue, unsigned int value);
int blocking_queue_pop(BlockingQueueT* queue, unsigned int* value);

int blocking_queue_empty(BlockingQueueT* queue);
int blocking_queue_length(BlockingQueueT* queue);

void blocking_queue_terminate(BlockingQueueT* queue);

#endif
