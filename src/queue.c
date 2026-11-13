#include "queue.h"

// The item struct that holds the items pointer
typedef struct Item {
	void* item;
	struct Item* next;
} Item;

/*
 * Explanation: creates a queue
 *
 * Return:
 *	Success --> pointer to the queue
 *	Error	--> NULL
*/
QUEUE* createQ() {
	QUEUE* queue = (QUEUE*) malloc(sizeof(QUEUE));
	if(queue == NULL) {
		return NULL;
	}

	queue->front = NULL;
	queue->back = NULL;

	return queue;
}

/*
 * Explanation: enqueue a pointer to the end of queue
 *
 * Arguments:
 * 	(queue) --> pointer to the queue
 * 	(item) --> pointer to add to the queue
 *
 * Return:
 *	Success --> 0
 *	Error	--> -1
*/
int enqueue(QUEUE* queue, void* item) {
	if(queue == NULL || item == NULL) {
		return -1;
	}

	Item* newItem = (Item*) malloc(sizeof(Item));
	if(newItem == NULL) {
		return -1;
	}

	newItem->item = item;
	newItem->next = NULL;

	if(queue->front == NULL) {
		queue->front = newItem;
		queue->back = newItem;
		newItem = NULL;
		return 0;
	}

	((Item*) queue->back)->next = newItem;
	queue->back = newItem;

	return 0;
}

/*
 * Explanation: dequeues the front of the queue
 *
 * Arguments:
 * 	(queue) --> pointer to the queue
 *
 * Return:
 *	Success --> pointer in the front of queue
 *	Error	--> NULL
*/
void* dequeue(QUEUE* queue) {
	if(queue == NULL) {
		return NULL;
	}

	if(queue->front == NULL) {
		return NULL;
	}

	void* retItem = ((Item*) queue->front)->item;

	if(queue->front == queue->back) {
		queue->front = NULL;
		queue->back = NULL;
		return retItem;
	}

	queue->front = ((Item*) queue->front)->next;

	return retItem;
}

/*
 * Explanation: frees up items still in the queue and frees the queue itself
 *
 * Arguments:
 * 	(queue) --> pointer to the queue
 *
 * Note: pointers passed to queue aren't freed
*/
void free_queue(QUEUE* queue) {
	Item* currItem = (Item*) queue->front;

	while(currItem != NULL) {
		Item* temp = currItem;
		currItem = currItem->next;
		free(temp);
		temp = NULL;
	}

	free(queue);
	queue = NULL;
}
