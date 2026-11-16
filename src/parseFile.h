#ifndef PARSEFILE_H
#define PARSEFILE_H

// Standard C Libraries
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Custom C Libraries
#include "queue.h"
#include "FuncDocInfo.h"

// Function Declarations
int parseFile(char* pathOfFile, QUEUE* queue);

#endif
