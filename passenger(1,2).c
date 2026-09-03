#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "passenger.h"

// PASSENGER DASHBOARD MENU
void passenger_login(char input_username[], int student, struct booked_trip trips[], int *trips_count) {
    int choice;
    struct route routes[7] = {
        {"Zakynthos", "ZAK", 60.0, 80.0, 120.0, 100.0},
        {"Lefkada",   "LEF", 80.0, 100.0, 140.0, 100.0},
        {"Kerkyra",   "KER", 60.0, 80.0, 120.0, 100.0},
        {"Kefalonia", "KEF", 55.0, 75.0, 115.0, 100.0},
        {"Ithaki",    "ITH", 50.0, 70.0, 110.0, 100.0},
        {"Paxoi",     "PAX", 65.0, 85.0, 125.0, 100.0},
        {"Kithira",   "KIT", 90.0, 95.0, 135.0, 100.0}
    };
    int routes_count = 7;

    while (1) {
        printf("\n===== PASSENGER DASHBOARD =====\n");
        printf("1. View Available Routes\n");
        printf("2. Book Voyage\n");
        printf("3. Payment\n");
        printf("4. Generate Receipt\n");
        printf("5. Logout\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                view_routes(routes, routes_count);
                break;
            case 2:
                book_voyage(routes, routes_count, input_username, student, trips, trips_count);
                break;
            case 3:
                payment(trips,*trips_count);
                break;
            case 4:
                generate_receipt(trips,*trips_count);
                break;
            case 5:
                return;
            default:
                break;
        }
    }
}


//Ταξινόμηση με βάση τον κωδικό ή το κόστος καταστρώματος
 void sort_destinations(Route a[],int n) {
    char choice[10];
    printf("\nSort routes by 'code' or 'deck':\n ");
    scanf("%9s", choice);

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n - i; j++) {
            if (strcmp(choice, "code") == 0) {
            if (strcmp(a[j].code, a[j + 1].code) > 0) {  
               Route temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
         else if (strcmp(choice, "deck") == 0) {
         if (a[j].deck > a[j + 1].deck) {
               Route temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
         }
     } else {
        printf("Wrong information.Please try again\n");
    }
  }
 }
}
// Εμφάνιση διαθέσιμων επιλογών ταξιδιού
void view_routes(Route routes[], int routes_count) {
    sort_destinations(routes,routes_count);
    printf("\n--- Available Routes ---\n");
    for (int i = 0; i < routes_count; i++) {
        printf("trip: %-12s | id_trip: %s | deck: %.2f€\n", 
               routes[i].port, routes[i].code, routes[i].deck);
    }
}

// 1. Σύγκριση ημερομηνιών
int compareDates(struct date d1, struct date d2) {
    if (d1.yyyy > d2.yyyy) return 1;
    if (d1.yyyy < d2.yyyy) return -1;

    if (d1.mm > d2.mm) return 1;
    if (d1.mm < d2.mm) return -1;

    if (d1.dd > d2.dd) return 1;
    if (d1.dd < d2.dd) return -1;

    return 0; 
}

// 2. Έλεγχος αν η νέα ημερομηνία είναι μεταγενέστερη των προηγούμενων ταξιδιών
int validate_new_booking_date(char current_username[], struct date new_dep, struct booked_trip booked_trips[], int total_trips) {
    for (int i = 0; i < total_trips; i++) {
        if (strcmp(booked_trips[i].username, current_username) == 0) {
            struct date max_existing_date;

            if (booked_trips[i].trip_type == 1) {
                max_existing_date = booked_trips[i].return_date;
            } else {
                max_existing_date = booked_trips[i].departure_date;
            }
            if (compareDates(max_existing_date, new_dep) >= 0) {
                return 0; // Άκυρη ημερομηνία
            }
        }
    }

    return 1; // Έγκυρη ημερομηνία (είναι μετά από όλες τις προηγούμενες)
}

// 3. Παραγωγή μοναδικού αναγνωριστικού ταξιδιού
void generate_voyage_ID(char voyage_id[], struct date dep_date, char port_code[], char username[]) {
    int flag = 2026;
    sprintf(voyage_id, "%02d%02d%04d%s-%s", 
            dep_date.dd, dep_date.mm, dep_date.yyyy, 
            port_code, username);
}

// 4. Προσθήκη νέας κράτησης στον πίνακα
void add_booking(struct booked_trip booked_trips[], int *total_trips, struct booked_trip new_trip) {
    booked_trips[*total_trips] = new_trip;
    (*total_trips)++;
}

// 5. Συνάρτηση Κράτησης Ταξιδιού
void book_voyage(struct route routes[], int routes_count, char username[], int student, struct booked_trip trips[], int *trips_count) {
    if (*trips_count >= MAX_TRIPS) {
        printf("No more reservations allowed.\n");
        return;
    }

    struct date d1, d2;
    char code[10];
    int seat_type, take_car, trip_type;
    float initial_cost = 0.0, return_cost = 0.0, total_cost = 0.0;
    int i;

    // Εισαγωγή & έλεγχος ημερομηνίας αναχώρησης
    printf("Departure date: ");
    scanf("%d %d %d", &d1.dd, &d1.mm, &d1.yyyy);

    if (!validate_new_booking_date(username, d1, trips, *trips_count)) {
        printf("Invalid departure date. Must be after previous trips.\n");
        return;
    }
      //Επιλογή προορισμού
       int found = 0;

       printf("Trip Id / Port Code: ");
       scanf("%9s", code);

      for (i = 0; i < routes_count; i++) {
        if (strcmp(routes[i].code, code) == 0) {
        found = 1; 
        break;     
    }
}

if (found == 0) {
    printf("Port has not been found. Try again!\n");
}
        
    // Επιλογή θέσης
    printf("Choose seat type (0 for deck, 1 for aircraft type, 2 for cabin): ");
    scanf("%d", &seat_type);

    if (seat_type == 0) {
        initial_cost = routes[i].deck;
    } else if (seat_type == 1) {
        initial_cost = routes[i].aircraft_type;
    } else {
        initial_cost = routes[i].cabin;
    }

    // Επιλογή αυτοκινήτου
    printf("Car (1 for yes, 0 for no): ");
    scanf("%d", &take_car);
    if (take_car == 1) {
        initial_cost += routes[i].car;
    }

    // Τύπος ταξιδιού
    printf("Type of trip (1 for return, 0 for no return): ");
    scanf("%d", &trip_type);

      // Αν το ταξίδι είναι μετ' επιστροφής (trip_type == 1)
    if (trip_type == 1) {
    do {
        printf("Return date: ");
        scanf("%d %d %d", &d2.dd, &d2.mm, &d2.yyyy);

        // 1. Έλεγχος αν η ημερομηνία επιστροφής είναι πριν την αναχώρηση
        if (d2.yyyy < d1.yyyy || 
           (d2.yyyy == d1.yyyy && d2.mm < d1.mm) || 
           (d2.yyyy == d1.yyyy && d2.mm == d1.mm && d2.dd < d1.dd)) {
            printf("Invalid return date! Must be on or after departure date (%02d/%02d/%04d).\n", 
                   d1.dd, d1.mm, d1.yyyy);
            continue;
        }

        // 2. Έλεγχος αν η ημερομηνία επιστροφής είναι μετά από προηγούμενες κρατήσεις του χρήστη
        if (!validate_new_booking_date(username, d2, trips, *trips_count)) {
            printf("Invalid return date! Must be after all previous trips.\n");
            continue;
        }

        break; 
    } while (1);
        return_cost = 0.75 * initial_cost;
    }

    total_cost = initial_cost + return_cost;

    // Έκπτωση φοιτητή
    if (student == 1) {
        total_cost /= 2.0;
    }

    // Δημιουργία και αποθήκευση της νέας κράτησης
    struct booked_trip new_trip;
    strcpy(new_trip.username, username);
    new_trip.departure_date = d1;
    new_trip.trip_type = trip_type;
    new_trip.full_cost = total_cost;
    new_trip.seat_type = seat_type;
    new_trip.take_car = take_car;
    strcpy(new_trip.status, "Pending");

    if (trip_type == 1) {
        new_trip.return_date = d2;
    }

    generate_voyage_ID(new_trip.trip_id, d1, routes[i].code, username);
    add_booking(trips, trips_count, new_trip);

    printf("Booking successful! Voyage ID: %s | Total Cost: %.2f€\n", new_trip.trip_id, total_cost);
}

