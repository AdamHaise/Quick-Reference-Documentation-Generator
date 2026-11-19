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
	pthread_mutex_init(&(queue->LOCK), NULL);
	pthread_cond_init(&(queue->COND_VAR), NULL);
	queue->SIGNAL_FLAG = true;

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

	pthread_mutex_lock(&(queue->LOCK));

	if(queue->front == NULL) {
		queue->front = newItem;
		queue->back = newItem;
		newItem = NULL;
		queue->SIGNAL_FLAG = false;
		pthread_cond_signal(&(queue->COND_VAR));
		pthread_mutex_unlock(&(queue->LOCK));
		return 0;
	}

	((Item*) queue->back)->next = newItem;
	queue->back = newItem;

	queue->SIGNAL_FLAG = false;
	pthread_cond_signal(&(queue->COND_VAR));
	pthread_mutex_unlock(&(queue->LOCK));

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

	pthread_mutex_lock(&(queue->LOCK));

	void* retItem = ((Item*) queue->front)->item;

	if(queue->front == queue->back) {
		free(queue->front);
		queue->front = NULL;
		queue->back = NULL;
		pthread_mutex_unlock(&(queue->LOCK));
		return retItem;
	}

	Item* temp = ((Item*) queue->front)->next;
	free(queue->front);
	queue->front = temp;

	pthread_mutex_unlock(&(queue->LOCK));

	return retItem;
}

/*
 * Explanation: dequeues the front of the queue and blocks while queue is empty
 *
 * Arguments:
 * 	(queue) --> pointer to the queue
 *
 * Return:
 *	Success --> pointer in the front of queue
 *	Error	--> NULL
*/
void* blocking_dequeue(QUEUE* queue) {
	if(queue == NULL) {
		return NULL;
	}

	pthread_mutex_lock(&(queue->LOCK));

	if(queue->front == NULL) {
		while(queue->SIGNAL_FLAG) {
			pthread_cond_wait(&queue->COND_VAR, &queue->LOCK);
		}
	}

	void* retItem = ((Item*) queue->front)->item;

	if(queue->front == queue->back) {
		free(queue->front);
		queue->front = NULL;
		queue->back = NULL;
		queue->SIGNAL_FLAG = true;
		pthread_mutex_unlock(&(queue->LOCK));
		return retItem;
	}

	Item* temp = ((Item*) queue->front)->next;
	free(queue->front);
	queue->front = temp;

	pthread_mutex_unlock(&(queue->LOCK));

	return retItem;
}

/*
 * Explanation: check if the queue is empty
 *
 * Arguments:
 * 	(queue) --> pointer to the queue
 *
 * Return:
 *	Success --> 1
 *	Error	--> 0
*/
int isQEmpty(QUEUE* queue) {
	if(queue->front == NULL) {
		return 1;
	}
	
	return 0;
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

	queue->front = NULL;
	queue->back = NULL;
	pthread_mutex_destroy(&(queue->LOCK));
	pthread_cond_destroy(&(queue->COND_VAR));
	free(queue);
	queue = NULL;
}
