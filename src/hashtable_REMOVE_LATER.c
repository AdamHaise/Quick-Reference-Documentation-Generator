#include "hashtable.h"

#define DEFAULT_HASHTABLE_SIZE 1024

// Item Struct
typedef struct Item {
	void* value;
	struct Item* next;
} Item;

// Function Definitions


/*
 * Explanation: creates the hash table
 *
 * Return:
 *	Success --> HashTable pointer
 *	Error	--> NULL
*/
HashTable* create_HashTable() {
	// generating the hash table struct memory
	HashTable* ht = (HashTable*) malloc(sizeof(HashTable));
	if(ht == NULL) return NULL;

	// generating the table memory
	Item** table = (Item**) malloc(sizeof(Item*) * DEFAULT_HASHTABLE_SIZE);
	if(table == NULL) return NULL;

	for(int i = 0; i < DEFAULT_HASHTABLE_SIZE; i++) {
		table[i] = NULL;
	}

	// building the hash table
	ht->table = table;
	ht->length = DEFAULT_HASHTABLE_SIZE;

	return ht;
}


/*
 * Explanation: generates the hash index from the passed value
 *
 * Arguments:
 * 	(ht) --> pointer to the hash table
 * 	(value) --> pointer to add to the value
 *
 * Return:
 *	Success --> unsigned long long hash value
*/
static unsigned long long hash_HashTable(HashTable* ht, void* value) {
	return ((unsigned long long) value) % ht->length;
}

/*
 * Explanation: checks if the value already exists in the hash table
 *
 * Arguments:
 * 	(ht) --> pointer to the hash table
 * 	(value) --> pointer to add to the value
 *
 * Return:
 *	Success --> true
 *	Error	--> false
*/
bool exists_HashTable(HashTable* ht, void* value) {
	// getting hash
	unsigned long long hash = hash_HashTable(ht, value);

	// checking if value exists
	if(((Item**) ht->table)[hash] != NULL) {
		Item* temp = ((Item**) ht->table)[hash];

		if(temp->value == value) return true;

		while(temp->next != NULL) {
			temp = temp->next;
			if(temp->value == value) return true;
		}
	}

	return false;
}

/*
 * Explanation: inserts a value to the hash table
 *
 * Arguments:
 * 	(ht) --> pointer to the hash table
 * 	(value) --> pointer to add to the value
 *
 * Return:
 *	Success --> 0
 *	Error	--> -1
*/
int insert_HashTable(HashTable* ht, void* value) {
	// check if the value already exists in hash table
	if(exists_HashTable(ht, value)) return -1;

	// hashing value
	unsigned long long hash = hash_HashTable(ht, value);

	// creating the Item struct
	Item* item = (Item*) malloc(sizeof(Item));
	if(item == NULL) return -1;

	item->value = value;
	item->next = NULL;

	// checking for collisions and inserting the value
	if(((Item**) ht->table)[hash] != NULL) {
		Item* temp = ((Item**) ht->table)[hash];

		while(temp->next != NULL) {
			temp = temp->next;
		}

		temp->next = item;

	} else {
		((Item**) ht->table)[hash] = item;
	}

	return 0;
}

/*
 * Explanation: cleans up the hash table's dynamic memory
 *
 * Arguments:
 * 	(ht) --> pointer to the hash table
 *
 * Note: value pointers passed to hash table aren't freed
*/
void clean_HashTable(HashTable* ht) {
	for(unsigned long long i = 0; i < ht->length; i++) {
		Item* curr = ((Item**) ht->table)[i];
		while(curr != NULL) {
			Item* next = curr->next;
			free(curr);
			curr = next;
		}
		((Item**) ht->table)[i] = NULL;
	}

	free(ht->table);
	ht->table = NULL;
	free(ht);
	ht = NULL;
}
