#include <stdio.h>
#include <string.h>

#include "structs.h"
#include "admin.h"

 struct user users[MAX_USERS];
 int user_count;
 struct booked_trip trips[MAX_TRIPS];
 int trips_count;

// Συνάρτηση επιβεβαίωσης στοιχείων σύνδεσης
int check_login(char username[], char password[], struct user users[], int user_count) {
    // 1. Έλεγχος διαπιστευτηρίων Διαχειριστή 
    if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
        return 1; // Επιτυχής σύνδεση ως Admin
    }

    // 2. Έλεγχος διαπιστευτηρίων Επιβάτη στους εγγεγραμμένους χρήστες
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            return 2; // Επιτυχής σύνδεση ως Επιβάτης
        }
    }

    // 3. Λανθασμένα στοιχεία σύνδεσης
    printf("Invalid credentials __ \n");
    return 0; // Αποτυχία σύνδεσης
}
//ADMIN DASHBOARD MENU
void admin_login(struct user users[],int *user_count) {
  int choice;

  while(1){
    printf("\n=====ADMINISTRATION DASHBOARD=====\n");
    printf("1.Create Passenger\n");
    printf("2.Change Passenger Credentials\n");
    printf("3.Logout\n");
    printf("Choose Option: ");
    if(scanf("%d",&choice)!=1) {
        while(getchar()!= '\n');
        continue;
    }
    switch(choice) {
        case 1: 
         create_new_passenger(users,user_count);
         break;
        case 2:
          change_passenger_credentials(users,*user_count);
          break;
        case 3:
           printf("Logging out from Admin Dashboard");
           return;
         default:
            printf("Invalid choice! System only accepts 1,2 or 3");
            break;
    }
  }
}

// Εγγραφή νέου πελάτη από διαχειριστή 
void create_new_passenger(struct user users[], int *user_count) {
    struct user new_user;
    int exists;

    if (*user_count >= MAX_USERS) {
        printf("Maximum number of users reached.\n");
        return;
    }

    printf("Name: ");
    scanf("%19s", new_user.name);

    printf("Surname: ");
    scanf("%19s", new_user.surname);

    do {
        printf("Age: ");
        scanf("%d", &new_user.age);
    } while (new_user.age < 18);

    do {
        printf("Card number: ");
        scanf("%16s", new_user.card_number);
    } while (strlen(new_user.card_number) != 16);

    do {
        printf("University student(1 for yes,0 for no): ");
        scanf("%d", &new_user.university_student);
    } while (new_user.university_student != 0 && new_user.university_student != 1);

    do {
        printf("Username: ");
        scanf("%19s", new_user.username);

        exists = username_exists(users, *user_count, new_user.username);
        if (exists)
            printf("Username already exists. Try again.\n");

    } while (exists);

    do {
        printf("Password: ");
        scanf("%19s", new_user.password);
    } while (strlen(new_user.password) != 7);

    users[*user_count] = new_user;
    (*user_count)++;

    printf("New client registered successfully!\n");
}
// Αλλαγή κωδικού πελάτη //
void change_passenger_credentials(struct user users[], int user_count) {
    char username[20];
    char new_password[20];

    printf("Give username: ");
    scanf("%19s", username);

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {

            do {
                printf("New password: ");
                scanf("%19s", new_password);
            } while (strlen(new_password) < 7);

            strcpy(users[i].password, new_password);
            printf("Password changed successfully!\n");
            return;
        }
    }

    printf("User not found.\n");
}
// Έλεγχος αν υπάρχει ηδη το username //
int username_exists(struct user users[MAX_USERS],int user_count,char input_username[]) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username,input_username) == 0) {
            return 1;
        }
    }
    return 0;
}

