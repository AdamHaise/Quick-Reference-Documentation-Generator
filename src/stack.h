#ifndef STACK_H
#define STACK_H

// Standard C Libraries
#include <stdlib.h>

// Stack Type Macro
#define STACK void*

// Function Declarations
void* create_stack();

int push_stack(STACK* stack, void* item);

void* pop_stack(STACK* stack);

void free_stack(STACK* stack);

#endif
