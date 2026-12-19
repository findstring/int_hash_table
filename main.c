#include "int_hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    INT_HT *table = int_hash_table_init(5);

    int_hash_table_insert(table, 1, "Apple");
    int_hash_table_insert(table, 6, "Banana");
    int_hash_table_insert(table, 11, "Orange");

    // Update an existing key
    int_hash_table_insert(table, 6, "Mango");

    // Negative keys
    int_hash_table_insert(table, -1, "Grape");
    int_hash_table_insert(table, -6, "Pineapple");

    int_hash_table_printf(table);

    printf("Containers: %d\n",
        int_hash_table_get_container_count(table));

    printf("Buckets: %d\n",
        int_hash_table_get_bucket_count(table));

    int_hash_table_free(table);
    return 0;

}