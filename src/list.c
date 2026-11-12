/*
 * list.c — Linked list operations. No user input/output in this file.
 */
#include <stdlib.h>

#include "list.h"

// A function that will look fo a number in a list, if number was found func will return the address of that node
// else it will return Null
// so make sure you are storing the return value of the func in a ptr to a node
Departure *list_find(Departure *head, int number)
{
    for (departure *ptr = head; ptr != NULL; ptr = ptr->next)
    {
        if (ptr->number == number)
        {
            return ptr;
        }
    }

    return NULL;
}


// Because this func will be used to insert departures, we insert at the end of the list to preserve order of departurs.
// This function returnes True if insertion was succesful
// Make sure to store func's return value and check if it was succesful when u use
bool list_insert(Departure **head, Departure *node)
{
    // The node passed to the func for insertion must exist
    if (node == NULL)
    {
        return false;
    }

    // Departure id must be unique
    if (list_find(*head, node->number) != NULL)
    {
        return false;
    }

    // Node will be at the end of the list, so gotta point to NULL
    node->next = NULL;

    /// Case 1:
    // Empty list of departers
    if (*head == NULL)
    {
        *head = node;
        return true;
    }


    ///Case 2:
    // Append at the enf of the list
    Departure *temp = *head;

    // reach the end of list
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    // Attatch node
    cur->next = node;
    return true;
}

bool list_delete(Departure **head, int number)
{
    // TODO: keep two pointers (prev, cur).
    //       Special case: deleting the first node changes *head.
    //       Unlink the node, then free() it.
    (void) head; (void) number;
    return false;
}

void list_sort_by_time(Departure **head)
{
    // TODO: sort using time_compare().
    //       Easiest: bubble sort that swaps node DATA (not links).
    //       Careful: if you swap data, keep each node's `next` pointer untouched.
    //       Advanced: insertion sort that relinks nodes into a new sorted list.
    (void) head;
}

int list_length(Departure *head)
{
    // TODO: count nodes while traversing.
    (void) head;
    return 0;
}

void list_free(Departure **head)
{
    // TODO: save cur->next BEFORE free(cur), then move on. Finally *head = NULL.
    (void) head;
}
