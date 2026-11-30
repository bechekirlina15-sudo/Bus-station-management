#ifndef STATION_H
#define STATION_H

#include "departure.h"   // departure, time
#ifndef DEST_NAME_MAX
#define DEST_NAME_MAX 64

#endif

//summary of one destination (used by statistics)
typedef struct {
    char name[DEST_NAME_MAX];  //destination name
    int  departures;           //number of departures to it
    int  capacity;             //total seats
    int  reserved;             // total reserved seats
} DestinationStat;

//declaration of the functions

void modify_time(Departure *head);
void search_departure(Departure *head, int choice);
void display_statistics(Departure **head);



#endif
