// Student: Jubile Don-Okhuofu ID: 20571985

#include "environment.h"
#include "simulator.h"
#include "utilities.h"
#include "evaluator.h"
#include "list.h"
#include "logger.h"

#include <pthread.h>
#include <stdio.h>

static unsigned int env_thread_count;
static unsigned int env_iterations;
static unsigned int env_batch_size;
static pthread_t *terminating_threads;
static pthread_t *blocking_threads;
static pthread_t *infinite_threads; 

void *terminating_routine(void *arg);
void *blocking_routine(void *arg);
void *infinite_routine(void *arg);
void execute_routine_tasks(EvaluatorCodeT const code, int is_infinte_routine);

void environment_start(unsigned int thread_count,
		       unsigned int iterations,
		       unsigned int batch_size) {
	env_thread_count = thread_count; 
	env_iterations = iterations;
	env_batch_size = batch_size;
	terminating_threads = alloc_threads(thread_count);
	blocking_threads = alloc_threads(thread_count);
	infinite_threads = alloc_threads(thread_count);
	create_threads(terminating_threads, thread_count, terminating_routine, NULL);
	create_threads(blocking_threads, thread_count, blocking_routine, NULL);
	create_threads(infinite_threads, thread_count, infinite_routine, NULL);
}

void environment_stop() {
	cleanup_threads(terminating_threads, env_thread_count);
	cleanup_threads(blocking_threads, env_thread_count);
	cleanup_threads(infinite_threads, env_thread_count);
}

void *terminating_routine(void *arg){
	execute_routine_tasks(evaluator_terminates_after(5), 0);
}

void *blocking_routine(void *arg){
	execute_routine_tasks(evaluator_blocking_terminates_after(5), 0);
}

void *infinite_routine(void *arg){
	execute_routine_tasks(evaluator_infinite_loop, 1);
}

void execute_routine_tasks(EvaluatorCodeT const code, int is_infinte_routine){
	ProcessIdT pid;
	for(int i = 0; i < env_iterations; i++){
		for(int j = 0; j < env_batch_size; j++){
			pid = simulator_create_process(code);
			if(is_infinte_routine) simulator_kill(pid);
			simulator_wait(pid);
		}
	}
}


