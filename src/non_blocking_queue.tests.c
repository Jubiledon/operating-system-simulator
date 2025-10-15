// Student: Jubile Don-Okhuofu ID: 20571985

#include "non_blocking_queue.h"
#include "utilities.h"
#include "logger.h"

#include <assert.h>
#include <stdio.h>

void test_empty_creation_destruction(){
  printf("Test empty creation/destruction\n");
  NonBlockingQueueT* queue = (NonBlockingQueueT*) malloc(sizeof(struct NonBlockingQueue));
  non_blocking_queue_create(queue);
  assert(non_blocking_queue_empty(queue));
  assert(non_blocking_queue_length(queue) == 0);
  non_blocking_queue_destroy(queue);
}

void test_push(){
  printf("Test push\n");
  NonBlockingQueueT* queue = (NonBlockingQueueT*) malloc(sizeof(struct NonBlockingQueue));
  non_blocking_queue_create(queue);
  non_blocking_queue_push(queue, 2);
  assert(!non_blocking_queue_empty(queue));
  assert(non_blocking_queue_length(queue) == 1);
  assert(queue->succ->value == 2);
  non_blocking_queue_destroy(queue);
}

void test_pop(){
  printf("Test pop\n");
  NonBlockingQueueT* queue = (NonBlockingQueueT*) malloc(sizeof(struct NonBlockingQueue));
  non_blocking_queue_create(queue);
  non_blocking_queue_push(queue, 2);
  non_blocking_queue_push(queue, 3);
  unsigned int x = 5;
  non_blocking_queue_pop(queue, &x);
  assert(non_blocking_queue_length(queue) == 1);
  assert(x == 2);
}

int main() {
  test_empty_creation_destruction();
  test_push();
  test_pop();
  return 0;
}
