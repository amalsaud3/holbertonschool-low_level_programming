#include <stdio.h>
#include <stdlib.h>
#include "hash_tables.h"

int main(void)
{
    hash_table_t *ht = hash_table_create(1024);

    printf("%d\n", hash_table_set(ht, "hetairas", "a"));
    printf("%d\n", hash_table_set(ht, "mentioner", "b"));
    printf("%d\n", hash_table_set(ht, "hetairas", "c"));
    printf("%d\n", hash_table_set(ht, "", "x"));
    return (EXIT_SUCCESS);
}
