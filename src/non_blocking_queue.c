// Student: Jubile Don-Okhuofu ID: 20571985

#include "non_blocking_queue.h"
#include "utilities.h"
#include <assert.h>
#include <stdlib.h>

void non_blocking_queue_remove(NonBlockingQueueT* queue, struct NonBlockingQueue* node) {
  assert(queue);
  assert(node);
  assert(node != queue);
  node->pred->succ = node->succ;
  node->succ->pred = node->pred;
  checked_free(node);
}

void non_blocking_queue_create(NonBlockingQueueT* queue) {
  queue->pred = queue;
  queue->succ = queue;
  queue->value = 0;
}

int non_blocking_queue_empty(NonBlockingQueueT* queue) {
  return queue->succ == queue;
}

void non_blocking_queue_destroy(NonBlockingQueueT* queue) {
  assert(queue);
  while(!non_blocking_queue_empty(queue)) {
    non_blocking_queue_remove(queue, queue->succ);
  }
  checked_free(queue);
}

void non_blocking_queue_push(NonBlockingQueueT* queue, unsigned int value) {
  assert(queue);
  struct NonBlockingQueue* succ = queue->succ;
  assert(succ);
  while(succ->succ != queue){ // Traverse to last node in the queue
    succ = succ->succ;
    assert(succ);
  }
  // Append that node with the value
  struct NonBlockingQueue* node = alloc_non_blocking_queue();
  assert(node);
  node->value = value;
  node->pred = succ;
  node->succ = succ->succ;
  succ->succ = node;
}

int non_blocking_queue_pop(NonBlockingQueueT* queue, unsigned int* value) {
  assert(queue);
  if(!non_blocking_queue_empty(queue)){
    struct NonBlockingQueue* head = queue->succ;
    *value = head->value;
    non_blocking_queue_remove(queue, head);
    return 0;
  }
  return 1;
}

int non_blocking_queue_length(NonBlockingQueueT* queue) {
  assert(queue);
  struct NonBlockingQueue* succ = queue->succ;
  assert(succ);
  int queue_length = 0;
  while(succ != queue) {
    ++queue_length;
    succ = succ->succ;
    assert(succ);
  }
  return queue_length;
}
