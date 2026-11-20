
// reserve seat
void op_reserve_seat(Departure **head)
{
    Departure *d = ask_and_find(*head);
    if (d == NULL)
        return;

    if (departure_is_full(d)) {
        printf("Departure %d is full.\n", d->id);
        return;
    }

    d->reserved++;
    printf("Seat reserved (%d/%d).\n", d->reserved, d->capacity);
}


// cancel resarvation

void op_cancel_reservation(Departure **head)
{
    Departure *d = ask_and_find(*head);
    
    if (d == NULL)
        return;

    if (d->reserved == 0) {
        printf("Departure %d has no reservations to cancel.\n", d->id);
        return;
    }

    d->reserved--;
    printf("Reservation cancelled (%d/%d).\n", d->reserved, d->capacity);
}


// display
void op_display_all(Departure **head)
{
    if (*head == NULL) {
        printf("No departures.\n");
        return;
    }

    departure_print_header();
    for (Departure *cur = *head; cur != NULL; cur = cur->next)
        departure_print(cur);
}


//display_by time

void op_display_by_time(Departure **head)
{
    if (*head == NULL) {
        printf("No departures.\n");
        return;
    }

    list_sort_by_time(head);

    departure_print_header();
    for (Departure *cur = *head; cur != NULL; cur = cur->next)
        departure_print(cur);
}



