#include "lists.h"

/**
 * sum_dlistint - returns the sum of all values in a list
 * @head: pointer to the head of the list
 *
 * Return: sum of all values, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	int sum = 0;

	while (head != NULL)
	{
		sum += head->n;
		head = head->next;
	}

	return (sum);
}
