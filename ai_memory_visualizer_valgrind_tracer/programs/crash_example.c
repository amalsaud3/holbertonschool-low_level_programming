#include <stdlib.h>

int main(void)
{
    int *number;

    number = malloc(sizeof(int));
    if (number == NULL)
        return (1);

    number[1] = 25;

    free(number);
    return (0);
}
