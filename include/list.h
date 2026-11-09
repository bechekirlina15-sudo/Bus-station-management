/*
 * list.h — The singly linked list operations.
 *
 * Pure data-structure code: insert, delete, search, sort, free.
 * RULE: no printf / scanf in list.c. It only manipulates nodes and
 * returns results; talking to the user is station.c's job.
 *
 * Functions that may change the HEAD of the list take Departure **head.
 * Functions that only read the list take Departure *head.
 *
 * Depends on: departure.h
 */
#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include "departure.h"

/* Return the node with this number, or NULL if not found. */
Departure *list_find(Departure *head, int number);

/* Add a node to the list (at the end, or at the head — team's choice).
   Returns false if a departure with the same number already exists. */
bool list_insert(Departure **head, Departure *node);

/* Remove and free the node with this number.
   Returns false if no such departure exists. */
bool list_delete(Departure **head, int number);

/* Reorder the nodes in chronological order of departure time.
   (Bubble sort or insertion sort on the list.) */
void list_sort_by_time(Departure **head);

/* Number of nodes in the list. */
int list_length(Departure *head);

/* Free every node and set *head to NULL. */
void list_free(Departure **head);

#endif
