#include "lists.h"

/**
 * get_dnodeint_at_index - gets a node at a given index
 * @head: pointer to the head of the list
 * @index: index of the node, starting from 0
 *
 * Return: pointer to the node, or NULL if not found
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	unsigned int i = 0;

	while (head != NULL)
	{
		if (i == index)
			return (head);

		i++;
		head = head->next;
	}

	return (NULL);
}
