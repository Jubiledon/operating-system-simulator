// Student: Jubile Don-Okhuofu ID: 20571985

#include "simulator.h"
#include "list.h"
#include "non_blocking_queue.h"
#include "blocking_queue.h"
#include "utilities.h"
#include "logger.h"

#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
  ProcessIdT *available_pids;       
  int top;                 
  int max_processes;      
  pthread_mutex_t lock_request; // Mutex to protect stack requests
  pthread_mutex_t lock_return; // Mutex to protect stack returns
} ProcessIdManager;

typedef struct {
  ProcessIdT pid;              
  ProcessStateT state;         
  EvaluatorCodeT code;         
  unsigned int PC;   
  pthread_mutex_t wait_mutex; // Wait for process to finish   
} ProcessT;

static pthread_t *threads;
static int** thread_ids;
static pthread_mutex_t sim_mutex;
static int sim_thread_count;
static int sim_max_processes;
static volatile int is_simulator_running;
ProcessIdManager pid_manager;
ProcessT *process_table;
BlockingQueueT* ready_queue;
static BlockingQueueT *event_queue;

void *simulator_routine(void *thread_id);
void handle_evaluation_result(int thread_id, ProcessIdT pid, ProcessT *process, EvaluatorResultT result);
void process_id_manager_init(int max_processes);
ProcessIdT request_process_id();
void return_process_id(ProcessIdT pid);
void process_id_manager_destroy();
void initialise_process_table(int max_processes);

void simulator_start(int thread_count, int max_processes) {
  int i;

  is_simulator_running = 1;
  sim_thread_count = thread_count;
  sim_max_processes = max_processes;

  threads = alloc_threads(thread_count); 
  thread_ids = (int**) checked_malloc(sizeof(int*) * thread_count);
  ready_queue = alloc_blocking_queue();
  event_queue = alloc_blocking_queue();

  pthread_mutex_init(&sim_mutex, NULL);
  blocking_queue_create(ready_queue);
  blocking_queue_create(event_queue);
  process_id_manager_init(max_processes); 
  initialise_process_table(max_processes);

  for (i = 0; i < thread_count; i++) { // Initialize thread IDs
    thread_ids[i] = (int*) checked_malloc(sizeof(int));
    *thread_ids[i] = i;
  }

  create_threads(threads, thread_count, simulator_routine, (void**)thread_ids);
}

void simulator_stop() {
  is_simulator_running = 0;
  blocking_queue_terminate(event_queue);
  blocking_queue_terminate(ready_queue);
  cleanup_threads(threads, sim_thread_count); 
  blocking_queue_destroy(event_queue);
  blocking_queue_destroy(ready_queue);
  checked_free(thread_ids);
  checked_free(process_table);
  process_id_manager_destroy();
  pthread_mutex_destroy(&sim_mutex);
}

ProcessIdT simulator_create_process(EvaluatorCodeT const code) {
  ProcessIdT pid = request_process_id();
  process_table[pid].pid = pid;
  process_table[pid].state = ready;
  process_table[pid].code = code;
  process_table[pid].PC = 0;
  pthread_mutex_init(&process_table[pid].wait_mutex, NULL);
  pthread_mutex_lock(&process_table[pid].wait_mutex);
  blocking_queue_push(ready_queue, pid);
  log_message("Process ID %d has been created.", pid);
  return pid;
}

void simulator_wait(ProcessIdT pid) {
  log_message("Waiting for process %d.", pid);
  ProcessT *process = &process_table[pid];
  pthread_mutex_lock(&process->wait_mutex); // Wait for process to finish
  assert(process->state == terminated);
  process->PC = 0; 
  process->state = unallocated;
  pthread_mutex_unlock(&process->wait_mutex);
  pthread_mutex_destroy(&process->wait_mutex);
  return_process_id(pid);
}

void simulator_kill(ProcessIdT pid) {
  process_table[pid].state = terminated;
  log_message("Process %d has been killed", pid);
}

void simulator_event() {
  assert(process_table);
  ProcessIdT pid;
  if (blocking_queue_pop(event_queue, &pid) == 0){
    assert(pid >= 0);
    assert(pid < sim_max_processes);
    pthread_mutex_lock(&sim_mutex);
    process_table[pid].state = ready;
    blocking_queue_push(ready_queue, pid);
    pthread_mutex_unlock(&sim_mutex);
    log_message("Process %d moved from event queue to ready queue", pid);
  }
}

void *simulator_routine(void *arg){
  int thread_id = *(int*)arg;
  log_message("Thread with ID %d has started", thread_id);
  
  ProcessIdT pid;
  ProcessT *current_process;

  while(is_simulator_running){
    if(blocking_queue_pop(ready_queue, &pid) != 0){
      break;
    }
    current_process = &process_table[pid];

    pthread_mutex_lock(&sim_mutex);
    if (current_process->state != ready) {
      pthread_mutex_unlock(&sim_mutex);
      continue;
    }
    current_process->state = running;
    pthread_mutex_unlock(&sim_mutex);

    EvaluatorResultT const result = evaluator_evaluate(current_process->code, current_process->PC);
    
    pthread_mutex_lock(&sim_mutex);
    current_process->PC = result.PC;
    handle_evaluation_result(thread_id, pid, current_process, result);
    pthread_mutex_unlock(&sim_mutex);  
  }

  checked_free(arg);
  return NULL;
}

void handle_evaluation_result(int thread_id, ProcessIdT pid, ProcessT *process, EvaluatorResultT result) {
  if(process->state == terminated){ // Check if killed by simulator_kill()
    pthread_mutex_unlock(&process->wait_mutex);
    return;
  }

  switch (result.reason) {
    case reason_timeslice_ended:
      process->state = ready;
      blocking_queue_push(ready_queue, pid);
      break;

    case reason_terminated:
      process->state = terminated;
      pthread_mutex_unlock(&process->wait_mutex);
      break;

    case reason_blocked:
      process->state = blocked;
      blocking_queue_push(event_queue, pid);
      break;
  }
}

void initialise_process_table(int max_processes){
  process_table = checked_malloc(sizeof(ProcessT) * max_processes);
  for (int i = 0; i < max_processes; i++) {
    process_table[i].pid = -1;        
    process_table[i].state = unallocated;  
  }
}

void process_id_manager_init(int max_processes) {
  pid_manager.max_processes = max_processes;
  pid_manager.available_pids = malloc(sizeof(ProcessIdT) * max_processes);
  pid_manager.top = 0;
  pthread_mutex_init(&pid_manager.lock_request, NULL);
  pthread_mutex_init(&pid_manager.lock_return, NULL);
  for (int i = 0; i < max_processes; i++) { // Initialize the stack
      pid_manager.available_pids[i] = i;
  }
}

ProcessIdT request_process_id() {
  if(pid_manager.top == pid_manager.max_processes) { // Block if empty
    pthread_mutex_lock(&pid_manager.lock_request);
  }
  pthread_mutex_lock(&pid_manager.lock_request);
  ProcessIdT pid = pid_manager.available_pids[pid_manager.top];
  pid_manager.top++;
  pthread_mutex_unlock(&pid_manager.lock_request);
  return pid;
}

void return_process_id(ProcessIdT pid) {
  pthread_mutex_lock(&pid_manager.lock_return);
  assert(pid_manager.top > 0); // Ensure the stack isn't already full
  pid_manager.top--;
  pid_manager.available_pids[pid_manager.top] = pid;
  pthread_mutex_unlock(&pid_manager.lock_request);
  pthread_mutex_unlock(&pid_manager.lock_return);
}

void process_id_manager_destroy(){
  pthread_mutex_destroy(&pid_manager.lock_request);
  pthread_mutex_destroy(&pid_manager.lock_return);
  checked_free(pid_manager.available_pids);
}
