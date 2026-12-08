#ifndef HASHTABLE_H
#define HASHTABLE_H

// Standard C Libraries
#include <stdlib.h>
#include <stdbool.h>

// Hash Table Struct
typedef struct {
	void* table;
	unsigned long long length;
} HashTable;

// Function Declarations
HashTable* create_HashTable();

bool exists_HashTable(HashTable* ht, void* value);

int insert_HashTable(HashTable* ht, void* value);

void clean_HashTable(HashTable* ht);

#endif
