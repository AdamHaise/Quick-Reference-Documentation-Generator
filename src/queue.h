#ifndef QUEUE_H
#define QUEUE_H

// Standard C Libraries
#include <stdlib.h>

// Queue struct
typedef struct {
	void* front;
	void* back;
} QUEUE;

// Function Declarations
QUEUE* createQ();

int enqueue(QUEUE* queue, void* item);

void* dequeue(QUEUE* queue);

void free_queue(QUEUE* queue);

#endif
