/*
	MIT License

	Copyright (c) 2026 Moinak Debnath

	Permission is hereby granted, free of charge, to any person obtaining a copy
	of this software and associated documentation files (the "Software"), to deal
	in the Software without restriction, including without limitation the rights
	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
	copies of the Software, and to permit persons to whom the Software is
	furnished to do so, subject to the following conditions:

	The above copyright notice and this permission notice shall be included in all
	copies or substantial portions of the Software.

	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
	SOFTWARE.

*/

#ifndef INT_HASH_TABLE
#define INT_HASH_TABLE

#define INT_HASH_TABLE_VERSION "0.0.1"
#include <stdbool.h>

// struct for Hashtable
typedef struct INT_HT INT_HT;

// Function to initialize hashtable struct
// Returns an allocated Hashtable
INT_HT *int_hash_table_init(int size);

// Function to insert key and value to an element in the table
bool int_hash_table_insert(INT_HT *table, int key, const char *value);

// Function to get the value using key
// Returns the value at the key which is dynamically allocated , so free it.
char *int_hash_table_get_value(INT_HT *table, int key);

// Function to get container count of the hash table
int int_hash_table_get_container_count(INT_HT *table);

// Function to get bucket count of the hash table
int int_hash_table_get_bucket_count(INT_HT *table);

// Function to free an allocated hashtable
void int_hash_table_free(INT_HT *table);

// Function to print all the key-value pairs in the hashtable
void int_hash_table_printf(INT_HT *table);

#endif
