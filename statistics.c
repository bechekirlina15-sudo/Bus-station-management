//display statictics

void op_display_statistics(Departure **head)
{
    int count = 0, seats = 0, reserved = 0, full = 0;

    for (Departure *cur = *head; cur != NULL; cur = cur->next) {
        count++;
        seats    += cur->capacity;
        reserved += cur->reserved;
        if (departure_is_full(cur))
            full++;
    }

    if (count == 0) {
        printf("No departures.\n");
        return;
    }

   // prints depend on what other func hold
}
