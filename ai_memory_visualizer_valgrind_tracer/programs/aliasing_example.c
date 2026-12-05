#include <stdlib.h>
#include <stdio.h>

int main(void)
{
    int *first;
    int *alias;

    first = malloc(sizeof(int));
    if (first == NULL)
        return (1);

    *first = 100;
    alias = first;

    free(first);
    printf("Alias value: %d\n", *alias);

    return (0);
}
