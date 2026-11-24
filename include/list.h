
#ifndef LIST_H
#define LIST_H

#include <stdbool.h>
#include "departure.h"

// Return the node with this number, or NULL if not found
Departure *list_find(Departure *head, int number);

// Add a node to the list
// Returns false if a departure with the same number already exists
bool list_insert(Departure **head, Departure *node);

// Remove and free the node with this number.
   Returns false if no such departure exists. */
bool list_delete(Departure **head, int number);

// Reorder the nodes in chronological order of departure time.
   (Bubble sort or insertion sort on the list.) */
void list_sort_by_time(Departure **head);

// Number of nodes in the list. */
int list_length(Departure *head);

// Free every node and set *head to NULL. */
void list_free(Departure **head);

// Free every linked list of the program (departures, buses, destinations,
 //  reservations, logins) and set every head to NULL.
 //  Call it only AFTER save_and_quit().
void free_all_lists(void);

#endif
