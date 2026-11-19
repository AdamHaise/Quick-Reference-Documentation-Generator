#ifndef QUEUE_H
#define QUEUE_H

// Standard C Libraries
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

// Queue struct
typedef struct {
	void* front;
	void* back;
	pthread_mutex_t LOCK;
	pthread_cond_t COND_VAR;
	bool SIGNAL_FLAG;
} QUEUE;

// Function Declarations
QUEUE* createQ();

int enqueue(QUEUE* queue, void* item);

void* dequeue(QUEUE* queue);

void* blocking_dequeue(QUEUE* queue);

int isQEmpty(QUEUE* queue);

void free_queue(QUEUE* queue);

#endif
