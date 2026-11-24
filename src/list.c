
#include <stdlib.h>

#include "data.h"          // current_departure, past_departure, buses, destinations, reservations
#include "login.h"         // worker_logins, client_logins
#include "reservation.h"   // Reservation type
#include "list.h"

// A function that will look fo a number in a list, if number was found func will return the address of that node
// else it will return Null
// so make sure you are storing the return value of the func in a ptr to a node
Departure *list_find(Departure *head, int number)
{
    for (Departure *ptr = head; ptr != NULL; ptr = ptr->next)
    {
        if (ptr->departure_number == number)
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
    if (list_find(*head, node->departure_number) != NULL)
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
    temp->next = node;
    return true;
}


// Same as beffore check the return val of func
// if deletion was succesful the function free element on it's own
bool list_delete(Departure **head, int number)
{
    // To delete an element from a list, we need to ptrs to traverse it
    Departure *prev = NULL;
    Departure *cur = *head;

    // Keep traversing till we finde the number we want or we reached the end of the list
    while (cur != NULL && cur->departure_number != number)
    {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL)
    {
        return false;
    }

    if (prev == NULL)
    {
        *head = cur->next;

    }
    else
    {
        prev->next = cur->next;
    }

    free(cur);
    return true;



}


// Deliberately sorting the list by swapping the nodes
// Function takes the & of the head of the list, it will sort it and return nothing
void list_sort_by_time(Departure **head)
{
    Departure *sorted = NULL;
    Departure *cur = *head;

    while (cur != NULL)
    {
        Departure *next = cur->next;

        if (sorted == NULL || time_compare(cur->departure_time, sorted->time) < 0)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Departure *pos = sorted;
            while (pos->next != NULL && time_compare(pos->next->departure_time, cur->time) <= 0)
            {
                pos = pos->next;

            }

            cur->next = pos->next;
            pos->next = cur;
        }

        cur = next;
    }

    *head = sorted;
}
// counts nodes after 1 traversal
int list_length(Departure *head)
{
    int count = 0;
    for (Departure *cur = head; cur != NULL; cur = cur->next)
    {
        count++;
    }
    return count;
}

void list_free(Departure **head)
{
    Departure *cur = *head;
    while (cur != NULL)
    {
        Departure *next = cur->next;
        free(cur);
        cur = next;
    }

    *head = NULL;
}








void free_all_lists(void)
{
    /* Departures: reuse list_free() from this file */
    list_free(&current_departure);
    list_free(&past_departure);

    /* Buses */
    while (buses != NULL) {
        Bus *next = buses->next;
        free(buses);
        buses = next;
    }

    /* Destinations */
    while (destinations != NULL) {
        Destination *next = destinations->next;
        free(destinations);
        destinations = next;
    }

    /* Reservations */
    while (reservations != NULL) {
        Reservation *next = reservations->next;
        free(reservations);
        reservations = next;
    }

    /* Logins (already NULL if save_and_quit() saved them, so these do nothing then) */
    while (worker_logins != NULL) {
        Credentials *next = worker_logins->next;
        free(worker_logins);
        worker_logins = next;
    }
    while (client_logins != NULL) {
        Credentials *next = client_logins->next;
        free(client_logins);
        client_logins = next;
    }
}
