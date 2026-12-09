#ifndef WRITERS_H
#define WRITERS_H

// Standard C Libraries
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <pthread.h>

// Custom C Libraries
#include "queue.h"
#include "FuncDocInfo.h"

// Argument Structs
typedef struct {
	FuncDocInfo** PIPE;
	FILE* file;
	pthread_mutex_t* LOCK;
	pthread_barrier_t* BARRIER;
} WriterArgs;

typedef struct {
	QUEUE* jobQ;
	int fileCount;
} WriterHandlerArgs;

// Function Declarations
void* writerHandler(void* arg);

#endif
