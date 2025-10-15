// Student: Jubile Don-Okhuofu ID: 20571985

#include "blocking_queue.h"
#include "utilities.h"

#include <assert.h>
#include <stdlib.h>
#include <pthread.h>

void release_queue(BlockingQueueT* queue){
  pthread_mutex_lock(&queue->queue_lock);
  queue->is_blocked = 0;
  pthread_mutex_unlock(&queue->queue_lock);
  pthread_mutex_unlock(&queue->queue_empty_lock);
}

void block_queue(BlockingQueueT* queue){
  pthread_mutex_lock(&queue->queue_lock);
  queue->is_blocked = 1;
  pthread_mutex_unlock(&queue->queue_lock);
  pthread_mutex_lock(&queue->queue_empty_lock);
}

void destroy_blocking_queue_mutexes(BlockingQueueT* queue){
  pthread_mutex_destroy(&queue->queue_empty_lock);
  pthread_mutex_destroy(&queue->queue_lock);
}

void blocking_queue_remove(BlockingQueueT* queue, struct BlockingQueue* node) {
  assert(queue);
  assert(node);
  assert(node != queue);
  node->pred->succ = node->succ;
  node->succ->pred = node->pred;
  destroy_blocking_queue_mutexes(node);
  checked_free(node);
}

void blocking_queue_terminate(BlockingQueueT* queue) {
  assert(!queue->is_blocking_queue_terminate_called);
  queue->is_blocking_queue_terminate_called = 1;
  release_queue(queue);
}

void blocking_queue_create(BlockingQueueT* queue) {
  queue->pred = queue;
  queue->succ = queue;
  queue->value = 0;
  queue->is_blocking_queue_terminate_called = 0;
  queue->is_blocked = 0;
  pthread_mutex_init(&queue->queue_empty_lock,NULL);
  pthread_mutex_init(&queue->queue_lock,NULL);
}

int blocking_queue_empty(BlockingQueueT* queue) {
  return queue->succ == queue;
}

void blocking_queue_destroy(BlockingQueueT* queue) {
  assert(queue);
  while(!blocking_queue_empty(queue)) {
    blocking_queue_remove(queue, queue->succ);
  }
  destroy_blocking_queue_mutexes(queue);
  checked_free(queue);
}

void blocking_queue_push(BlockingQueueT* queue, unsigned int value) {
  assert(queue);
  pthread_mutex_lock(&queue->queue_lock);
  struct BlockingQueue* succ = queue->succ;
  assert(succ);
  while(succ->succ != queue){ // Traverse to last node in queue
    succ = succ->succ;
    assert(succ);
  }
  // Append that node with the value
  struct BlockingQueue* node = (BlockingQueueT*) malloc(sizeof(BlockingQueueT));
  assert(node);
  node->value = value;
  node->pred = succ;
  node->succ = succ->succ;
  succ->succ = node;
  pthread_mutex_unlock(&queue->queue_lock);
  release_queue(queue);
}

int blocking_queue_pop(BlockingQueueT* queue, unsigned int* value) {
  assert(queue);
  if(queue->is_blocking_queue_terminate_called){
    return 1;
  }
  
  if(blocking_queue_empty(queue)){
    block_queue(queue);
  }

  if(queue->is_blocking_queue_terminate_called){
    return 1;
  } else if(!blocking_queue_empty(queue)){
    struct BlockingQueue* head = queue->succ;
    *value = head->value;
    blocking_queue_remove(queue, head);
    return 0;
  } 
}

int blocking_queue_length(BlockingQueueT* queue) {
  assert(queue);
  struct BlockingQueue* succ = queue->succ;
  assert(succ);
  int queue_length = 0;
  while(succ != queue) {
    ++queue_length;
    succ = succ->succ;
    assert(succ);
  }
  return queue_length;
} 