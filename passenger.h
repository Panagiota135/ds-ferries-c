#ifndef PASSENGER_H
#define PASSENGER_H

#include "structs.h"

//Δηλώσεις συναρτήσεων passenger dashboard//
void passenger_login(char input_username[], int student, struct booked_trip trips[], int *trips_count);
void sort_destinations(Route a[],int n);
void view_routes(struct route routes[], int routes_count);
int compareDates(struct date d1, struct date d2);
int validate_new_booking_date(char current_username[], struct date new_dep, struct booked_trip booked_trips[], int total_trips);
void generate_voyage_ID(char id_trip[], struct date dep_date, char port_code[], char username[]);
void add_booking(struct booked_trip booked_trips[], int *total_trips, struct booked_trip new_trip);
void book_voyage(struct route routes[], int routes_count, char username[], int student, struct booked_trip trips[], int *trips_count);
void payment(struct booked_trip trips[], int trips_count);
void generate_receipt(struct booked_trip trips[], int trips_count);


#endif