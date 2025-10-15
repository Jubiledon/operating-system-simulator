#include "blocking_queue.h"
#include "utilities.h"

#include <assert.h>
#include <stdio.h>
#include <pthread.h>

void test_empty_creation_destruction(){
  printf("Test empty creation/destruction\n");
  BlockingQueueT* queue = (BlockingQueueT*) malloc(sizeof(struct BlockingQueue));
  blocking_queue_create(queue);
  assert(blocking_queue_empty(queue));
  assert(blocking_queue_length(queue) == 0);
  blocking_queue_destroy(queue);
}

void test_push(){
  printf("Test push\n");
  BlockingQueueT* queue = (BlockingQueueT*) malloc(sizeof(struct BlockingQueue));
  blocking_queue_create(queue);
  blocking_queue_push(queue, 2);
  assert(!blocking_queue_empty(queue));
  assert(blocking_queue_length(queue) == 1);
  assert(queue->succ->value == 2);
  blocking_queue_destroy(queue);
}

void test_pop_1(){
  printf("Test pop: Terminate called\n");
  BlockingQueueT* queue = (BlockingQueueT*) malloc(sizeof(struct BlockingQueue));
  blocking_queue_create(queue);
  blocking_queue_push(queue, 2);
  blocking_queue_push(queue, 3);
  unsigned int x = 5;
  blocking_queue_terminate(queue);
  blocking_queue_pop(queue, &x);
  assert(blocking_queue_length(queue) == 2);
  blocking_queue_destroy(queue);
}

void test_pop_2(){
  printf("Test pop: Empty queue -> Terminate called\n");
  BlockingQueueT* queue = (BlockingQueueT*) malloc(sizeof(struct BlockingQueue));
  blocking_queue_create(queue);
  unsigned int x = 5;
  blocking_queue_pop(queue, &x);
  blocking_queue_terminate(queue);
  assert(blocking_queue_empty(queue));
  assert(blocking_queue_length(queue) == 0);
  blocking_queue_destroy(queue);
}

void test_pop_3(){
  printf("Test pop: Empty queue -> Push called\n");
  pthread_t t = 0;
  BlockingQueueT* queue = (BlockingQueueT*) malloc(sizeof(struct BlockingQueue));
  blocking_queue_create(queue);
  unsigned int x = 5;
  pthread_create(&t, NULL, (void *)blocking_queue_pop(queue,&x),NULL);
  pthread_join(&t, NULL);
  return;
  blocking_queue_pop(queue, &x);
  blocking_queue_push(queue, 2);
  assert(x == 2);
  assert(blocking_queue_empty(queue));
  assert(blocking_queue_length(queue) == 0);
}

int main() {
  test_empty_creation_destruction();
  test_push();
  test_pop_1();
  test_pop_2();
  test_pop_3();
  return 0;
}
