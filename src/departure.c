#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "departure.h"
#include "list.h"

Departure *departure_create(
    int departure_number,
    char destination[100],
    char departure_time[20],  
    Bus assigned_bus   
            //the manager deals with the busses available
)
{
    Departure *new_departure = (Departure *)malloc(sizeof(Departure));

    if (new_departure == NULL) {
        fprintf(stderr, "Error: Memory allocation failed!\n");
        return NULL; // we can change how it is handled later :) 
}
    // 2. Assign the parameters to the struct fields
    new_departure->departure_number = departure_number;
    
    // Use strcpy for strings since they are character arrays
    strcpy(new_departure->destination, destination);
    strcpy(new_departure->departure_time, departure_time);
    
    new_departure->assigned_bus = assigned_bus;                   //the assigned bus already exists in the linked list of busses u_u
    
    // Initial available seats start equal to the total bus capacity, because no one reserved a seat yet
    new_departure->available_seats = assigned_bus.bus_capacity; 
    new_departure->next = NULL;

    return new_departure;
}

void add_departure(           //this is the func that callls create departure and adds it to the list
    Departure **head,
    int departure_number,
    char destination[100],
    char departure_time[20],
    Bus assigned_bus 
)
{
    Departure *new_departure = create_departure(departure_number, destination, departure_time, assigned_bus);
    if (new_departure == NULL) {
        return; // Allocation failed, bail out safely
    }

    list_insert( head,new_departure);
}



void delete_departure(Departure **head, int departure_number) {


    list_remove_departure(head, departure_number);   //the list function takes care of the special cases :=}
}

void departure_print_header(void)
{
    printf("+--------+----------------------+------------+------------+------------+\n"); //asthetics amiright :]
    
    // column titles
    printf("| %-6s | %-20s | %-10s | %-10s | %-10s |\n", 
           "No.", "Destination", "Time", "Capacity", "Available");
           
    //line underneath the header
    printf("+--------+----------------------+------------+------------+------------+\n");
}



void departure_print(const Departure *d)
{
    if (d == NULL) {
        return;
    }

    // Print a single row matching the column widths and pipes
    printf("| %-6d | %-20s | %-10s | %-10d | %-10d |\n",
           d->departure_number,
           d->destination,
           d->departure_time,
           d->assigned_bus.bus_capacity,
           d->available_seats);

    //line underneath the departure info
    printf("+--------+----------------------+------------+------------+------------+\n");
}



void print_departure_list(Departure *head) {
    departure_print_header();
    
    Departure *current = head;
    while (current != NULL) {
        departure_print(current);
        current = current->next;
    }

}



void print_ordered_departure_list(Departure **head){


    list_sort_by_time(head);
    print_departure_list(*head);
}




bool departure_is_full(Departure *departure)
{
    // the number of available seats decreases every time one reserves a seat ( U =U)/
    if (departure->available_seats == 0)
     {
        return true;
     }
    
    return false;
}

