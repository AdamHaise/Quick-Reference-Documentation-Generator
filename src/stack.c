#include "stack.h"

// The item struct that holds the items pointer
typedef struct {
	void* item;
	Item* next;
} Item;

// stack head
static Item* HEAD = NULL;

/*
 * Explanation: push a pointer to the top of stack
 *
 * Arguments:
 * 	(item) --> pointer to add to the stack
 *
 * Return:
 *	Success --> 0
 *	Error	--> -1
*/
int push(void* item) {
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
	return 0;
}

/*
 * Explanation: pops the top of the stack
 *
 * Return:
 *	Success --> void* of the item on top of the stack
 *	Error	--> NULL
*/
void* pop() {
	if(HEAD == NULL) {
		return NULL;
	}

	Item* temp = HEAD;
	HEAD = temp->next;

	void* retItem = temp->item;

	free(temp);
	temp = NULL;

	return retItem;
}

/*
 * Explanation: frees up the allocated memory still in the stack
*/
void freeStack() {
	while(HEAD != NULL) {
		Item* temp = HEAD;
		HEAD = temp->next;
		free(temp->item);
		temp->item = NULL;
		free(temp);
		temp = NULL;
	}
}
