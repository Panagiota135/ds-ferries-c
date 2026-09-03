#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Περιληψη απαραίτητων header αρχείων
#include "structs.h"
#include "admin.h"
#include "passenger.h"

#define MAX_USERS 30
#define MAX_TRIPS 50

int main() {
    
    // Δήλωση χρηστών και κρατήσεων
    struct user users[MAX_USERS];
    int user_count = 0; 

    struct booked_trip trips[MAX_TRIPS];
    int trips_count = 0;

    int choice;
    char username[20];
    char password[20];

    while (1) {
        system("cls");

        printf("=================================\n");
        printf(" DS FERRIES - Ticket Reservation \n");
        printf("=================================\n");
        printf("1. Login\n");
        printf("2. Exit\n");
        printf("Choose option: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Καθαρισμός input buffer σε περίπτωση λανθασμένης εισαγωγής
            continue;
        }

        if (choice == 2) {
            printf("You chose exit\n");
            break;
        }

        if (choice != 1) {
            printf("Try again!\n");
            system("pause");
            continue;
        }

        int attempts = 0;
        int login_status = 0;

        while (attempts < 3) {
            system("cls");

            printf("Login\n");
            printf("Username: ");
            scanf("%19s", username);
            printf("Password: ");
            scanf("%19s", password);

            // Έλεγχος διαπιστευτηρίων
            login_status = check_login(username, password, users, user_count);

            if (login_status == 1) {
                // Είσοδος ως Διαχειριστής (Admin)
                admin_login(users, &user_count);
                break;
            } 
            else if (login_status == 2) {
                // Εντοπισμός της φοιτητικής ιδιότητας του συνδεδεμένου επιβάτη
                int is_student = 0;
                for (int i = 0; i < user_count; i++) {
                    if (strcmp(users[i].username, username) == 0) {
                        is_student = users[i].university_student;
                        break;
                    }
                }

                // Είσοδος ως Επιβάτης
                passenger_login(username, is_student, trips, &trips_count);
                break;
            } 
            else {
                attempts++;
                printf("Wrong information __ Attempts left: %d\n", 3 - attempts);
                system("pause");
            }
        }

        if (attempts == 3) {
            printf("Fail. Return to main menu...\n");
            system("pause");
        }
    }

    return 0;
}


