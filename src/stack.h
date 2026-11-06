#ifndef STACK_H
#define STACK_H

// Standard C Libraries
#include <stdlib.h>

// Function Declarations
void* create_stack();

int push_stack(void** stack, void* item);

void* pop_stack(void** stack);

void free_stack(void** stack);

#endif
