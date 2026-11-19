#include "stack.h"

// The item struct that holds the items pointer
typedef struct Item {
	void* item;
	struct Item* next;
} Item;

/*
 * Explanation: push a pointer to the top of stack
 *
 * Arguments:
 * 	(stack) --> pointer to the stack pointer
 * 	(item) --> pointer to add to the stack
 *
 * Return:
 *	Success --> 0
 *	Error	--> -1
*/
int push_stack(STACK* stack, void* item) {
	Item* HEAD = (Item*) *stack;

	if(item == NULL) {
		return -1;
	}

	Item* newItem = (Item*) malloc(sizeof(Item));
	if(newItem == NULL) {
		return -1;
	}
	newItem->item = item;

	if(HEAD == NULL) {
		newItem->next = NULL;
		HEAD = newItem;
	} else {
		newItem->next = HEAD;
		HEAD = newItem;
	}

	newItem = NULL;

	*stack = HEAD;

	return 0;
}

/*
 * Explanation: pops the top of the stack
 *
 * Arguments:
 * 	(stack) --> pointer to the stack pointer
 *
 * Return:
 *	Success --> pointer on the top of the stack
 *	Error	--> NULL
*/
void* pop_stack(STACK* stack) {
	Item* HEAD = (Item*) *stack;

	if(HEAD == NULL) {
		return NULL;
	}

	Item* temp = HEAD;
	HEAD = temp->next;
	*stack = HEAD;

	void* retItem = temp->item;

	free(temp);
	temp = NULL;

	return retItem;
}

/*
 * Explanation: gets the size of the stack
 *
 * Arguments:
 * 	(stack) --> pointer to the stack pointer
 *
 * Return:
 *	Success --> int size of stack
 *	Error	--> -1
*/
int get_stack_size(STACK* stack) {
	Item* HEAD = (Item*) *stack;

	if(HEAD == NULL) {
		return -1;
	}

	int count = 0;
	while(HEAD != NULL) {
		HEAD = HEAD->next;
		count++;
	}

	return count;
}

/*
 * Explanation: frees up the allocated memory still in the stack
 *
 * Arguments:
 * 	(stack) --> pointer to the stack pointer
 *
 * Note: pointers passed to stack aren't freed
*/
void free_stack(STACK* stack) {
	Item* HEAD = (Item*) *stack;
	*stack = NULL;

	while(HEAD != NULL) {
		Item* temp = HEAD;
		HEAD = temp->next;
		free(temp);
		temp = NULL;
	}
}
