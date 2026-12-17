#include "main.h"

/**
 * check_divisor - checks if n is divisible by any number from i upward
 * @n: the number to check
 * @i: the current divisor
 *
 * Return: 1 if no divisor is found, otherwise 0
 */
int check_divisor(int n, int i)
{
	if (i * i > n)
		return (1);

	if (n % i == 0)
		return (0);

	return (check_divisor(n, i + 1));
}

/**
 * is_prime_number - checks if a number is prime
 * @n: the number to check
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (check_divisor(n, 2));
}
