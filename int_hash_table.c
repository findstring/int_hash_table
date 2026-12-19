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

#include "int_hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _CONTAINER {
    int key;                  // Key of the container
    char *value;              // Value for the Key
    bool filled;              // Whether container filled or not
    struct _CONTAINER *lpair; // linked container for duplicate hashes
} _CONTAINER;

struct INT_HT {
    _CONTAINER *buckets;      // Buckets for the table
    int container_count;      // Number of Containers in the Hashtable
    int bucket_count;         // Number of Buckets in the Hashtable
};

static int __hash(INT_HT *table, int key)
{
    if (!table || table->bucket_count <= 0)
        return -1;

    int index = key % table->bucket_count;

    return (index < 0) ? index + table->bucket_count : index;
}

static char *__alloc_val(const char *string)
{
    if (!string)
        return NULL;

    size_t size = strlen(string);

    char *value = malloc(size + 1);

    if (!value)
        return NULL;

    memcpy(value, string, size + 1);

    return value;
}

INT_HT *int_hash_table_init(int size)
{
    if (size <= 0)
        return NULL;

    INT_HT *table = malloc(sizeof(*table));

    if (!table)
        return NULL;

    table->buckets = calloc((size_t)size, sizeof(*table->buckets));

    if (!table->buckets) {
        free(table);
        return NULL;
    }

    table->bucket_count = size;
    table->container_count = 0;

    return table;
}

bool int_hash_table_insert(INT_HT *table, int key, const char *value)
{
    if (!table || !value)
        return false;
    int index = __hash(table, key);
    if(index == -1) return false;
    if(!table->buckets[index].filled){
        char *copy = __alloc_val(value);
        if (!copy)
            return false;
        table->buckets[index].key = key;
        table->buckets[index].value = copy;
        table->buckets[index].filled = true;
        table->buckets[index].lpair = NULL;
        table->container_count++;
        return true;
    }else if(table->buckets[index].key == key){
        char *copy = __alloc_val(value);
        if (!copy)
            return false;

        free(table->buckets[index].value);
        table->buckets[index].value = copy;
        return true;
    }else{
        _CONTAINER** scope = &table->buckets[index].lpair;

        while (*scope != NULL) {
            if ((*scope)->key == key) {
                char *copy = __alloc_val(value);
                if (!copy)
                    return false;

                free((*scope)->value);
                (*scope)->value = copy;
                return true;
            }

            scope = &(*scope)->lpair;
        }

        char *copy = __alloc_val(value);

        if (!copy)
            return false;

        _CONTAINER *node = malloc(sizeof(_CONTAINER));

        if (!node) {
            free(copy);
            return false;
        }

        node->key = key;
        node->value = copy;
        node->filled = true;
        node->lpair = NULL;

        *scope = node;
        table->container_count++;

        return true;
    }
}

char* int_hash_table_get_value(INT_HT *table, int key)
{
    int index = __hash(table, key);

    if (index == -1)
        return NULL;

    _CONTAINER *scope = &table->buckets[index];

    if (!scope->filled)
        return NULL;

    while (scope != NULL) {

        if (scope->key == key)
            return __alloc_val(scope->value);

        scope = scope->lpair;
    }

    return NULL;
}

int int_hash_table_get_container_count(INT_HT *table)
{
    if(!table) return -1;
    return table->container_count;
}

int int_hash_table_get_bucket_count(INT_HT *table)
{
    if(!table) return -1;
    return table->bucket_count;
}

void int_hash_table_free(INT_HT *table)
{
    if (!table)
        return;

    for (int i = 0; i < table->bucket_count; i++) {
        free(table->buckets[i].value);

        _CONTAINER *current = table->buckets[i].lpair;

        while (current) {
            _CONTAINER *next = current->lpair;

            free(current->value);
            free(current);

            current = next;
        }
    }

    free(table->buckets);
    free(table);
}

void int_hash_table_printf(INT_HT *table)
{
    if(!table) return;
    for(int i = 0; i < table->bucket_count; ++i){
        _CONTAINER *scope = &table->buckets[i];
        printf("%d) ", i);
        while(scope){
            if(scope->filled) printf("[%d : %s] ", scope->key, scope->value);
            scope = scope->lpair;
        }
        printf("\n");
    }

}
