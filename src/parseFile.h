#ifndef PARSEFILE_H
#define PARSEFILE_H

// Standard C Libraries
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

// Custom C Libraries
#include "queue.h"
#include "FuncDocInfo.h"

// ParseFileArgs struct
typedef struct {
	char* pathOfFile;
	QUEUE* queue;
} ParseFileArgs;

// Function Declarations
void* parseFile(void* arg);

#endif
