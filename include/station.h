#ifndef STATION_H
#define STATION_H

#include "departure.h"   // departure, time

#define DEST_NAME_MAX 64

//summary of one destination (used by statistics)
typedef struct {
    char name[DEST_NAME_MAX];  //destination name
    int  departures;           //number of departures to it
    int  capacity;             //total seats
    int  reserved;             // total reserved seats
} DestinationStat;

//declaration of the functions
void op_modify_time(Departure **head);
void op_search_departure(Departure **head);
void op_display_statistics(Departure **head);


#endif
