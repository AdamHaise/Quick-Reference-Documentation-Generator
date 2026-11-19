#ifndef STACK_H
#define STACK_H

// Standard C Libraries
#include <stdlib.h>

// Stack Type Macro
#define STACK void*

// Function Declarations
int push_stack(STACK* stack, void* item);

void* pop_stack(STACK* stack);

int get_stack_size(STACK* stack);

void free_stack(STACK* stack);

#endif
