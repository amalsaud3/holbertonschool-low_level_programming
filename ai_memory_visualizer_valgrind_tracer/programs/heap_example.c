#include <stdlib.h>

int main(void)
{
    int *numbers;

    numbers = malloc(10 * sizeof(int));
    if (numbers == NULL)
        return (1);

    numbers[10] = 42;
    return (0);
}
