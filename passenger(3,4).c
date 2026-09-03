#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structs.h"
#include "passenger.h"

//Πληρωμή Κράτησης
void payment(struct booked_trip trips[], int trips_count) {
int unpaid_found=0;
char current_id[50];   
printf("\n----Unpaid Bookings----\n");
for (int i = 0; i < trips_count; i++) {
        if (strcmp(trips[i].status, "Pending") == 0) {
            printf("ID: %s | Cost: %.2f | Status: %s\n", 
                   trips[i].trip_id, trips[i].full_cost, trips[i].status);
                   unpaid_found=1;
            }
        }
        //Έλεγχος αν υπάρχει κράτηση προς πληρωμή
        if(unpaid_found==0) {
            printf("No unpaid bookings found");
            return;
        }
        while(1){
           printf("\nEnter Trip ID to pay: ");
           scanf("%49s", current_id);

           while(getchar()!= '\n');
        
        for (int i = 0; i < trips_count; i++) {
            if (strcmp(trips[i].trip_id,current_id) == 0) {
                if (strcmp(trips[i].status, "Paid") == 0) {
                    printf("This reservation is already paid!\n");
                    return;
                }
                //Αλλαγή κατάστασης πληρωμής 
                strcpy(trips[i].status, "Paid");
                printf("Payment successful for Trip ID: %s\n", current_id);
                return;
            }
        }
        printf("Invalid Trip ID. Try again!\n");
    }
}
//'Εκδοση Απόδειξης/Τιμολογίου
void generate_receipt(struct booked_trip trips[], int trips_count) {
    char current_id[50];
    char type[10];
    int  paid_i=-1;

    if (trips_count == 0) {
        printf("\nNo bookings found in the system.\n");
        return;
    }

    printf("\nEnter Trip ID: ");
    scanf("%49s",current_id);

    //Καθαρισμός input buffer απο Enter
    while (getchar() != '\n');
    //1. Aναζήτση της κράτησης βασει του Trip ID
    for (int i = 0; i < trips_count; i++) {
        if (strcmp(trips[i].trip_id,current_id) == 0) {
            paid_i = i;
            break;
         }
      }
    //2.Έλεγχος αν βρέθηκε το ID
    if (paid_i == -1) {
        printf("No paid booking found with this Voyage ID.\n");
        return;
    }

    //3.Έλεγχος αν η κράτηση έχει πληρωθεί 
    if(strcmp(trips[paid_i].status,"Paid")!=0) {
        printf("\nError: Trip ID '%s' is not paid yet.Please complete payment!\n",current_id);
        return;
    }
    //4.Επιλογή τύπου παραστατικού
    printf("Type 'RECEIPT' for Receipt or 'INVOICE' for Invoice: ");
    scanf("%9s", type);
    while(getchar()!= '\n');
     //ΕΚΤΥΠΩΣΗ ΑΠΟΔΕΙΞΗΣ//
    if (strcmp(type, "RECEIPT") == 0) {
      printf("\n=========RECEIPT==========\n");
      printf("Passenger Username: %s\n",trips[paid_i].username);
      printf("Trip Id: %s\n",trips[paid_i].trip_id);
      printf("Departure date:%02d/%02d/%04d\n",trips[paid_i].departure_date.dd,trips[paid_i].departure_date.mm,
            trips[paid_i].departure_date.yyyy);
      if(trips[paid_i].trip_type==0){
         printf("Trip Type: One Way\n");
        }else{
          printf("Return date:%02d/%02d/%04d",trips[paid_i].return_date.dd,trips[paid_i].return_date.mm,
            trips[paid_i].return_date.yyyy);
            printf("\nTrip Type: Round Trip\n");
        }
        printf("\nSeat Type: %s\n", 
               trips[paid_i].seat_type == 0 ? "Deck" : 
               (trips[paid_i].seat_type == 1 ? "Aircraft Seat" : "Cabin"));
        printf("Car Included: %s\n", trips[paid_i].take_car ? "Yes" : "No");
        printf("Total Cost: %.2f€\n", trips[paid_i].full_cost);
        printf("Status: %s\n", trips[paid_i].status);
        printf("=========================================\n");

    }else if(strcmp(type,"INVOICE")==0) {
         int afm,tk;
         char address[21],company_name[21];


      // 1. Έλεγχος ΑΦΜ (Ακριβώς 9 ψηφία)
    do {
       printf("AFM:");
       scanf("%d", &afm);
    if (afm < 10000000 || afm > 999999999) {
        printf("Invalid AFM! Must be exactly 9 digits. Try again.\n");
    }
} while (afm < 10000000 || afm > 999999999);

// 2. Έλεγχος Διεύθυνσης (5 έως 20 χαρακτήρες)
 do {
    printf("Address: ");
    scanf(" %20s",address);
    if (strlen(address) < 5 || strlen(address) > 20) {
        printf("Invalid address! Length must be 5 to 20 characters. Try again.\n");
    }
} while (strlen(address) < 5 || strlen(address) > 20);
while (getchar() != '\n');

// 3. Έλεγχος ΤΚ (Ακριβώς 5 ψηφία)
 do {
    printf("TK: ");
    scanf("%d", &tk);
    if (tk < 10000 || tk > 99999) {
        printf("Invalid TK! Must be exactly 5 digits. Try again.\n");
    }
} while (tk < 10000 || tk > 99999);

// 4. Έλεγχος Ονόματος Εταιρίας (5 έως 20 χαρακτήρες)
 do {
    printf("Company Name (5-20 chars): ");
    scanf(" %20s",company_name);
    if (strlen(company_name) < 5 || strlen(company_name) > 20) {
        printf("Invalid company name! Length must be 5 to 20 characters. Try again.\n");
    }
} while (strlen(company_name) < 5 || strlen(company_name) > 20);

//ΕΚΤΥΠΩΣΗ ΤΙΜΟΛΟΓΙΟΥ//
printf("\n================ INVOICE ================\n");
printf("--- Company Details ---\n");
printf("Company Name: %s\n", company_name);
printf("AFM: %09d\n", afm);
printf("Address: %s\n", address);
printf("Postal Code (TK): %05d\n", tk);
printf("-----------------------------------------\n");
   
printf("--- Trip Details ---\n");
 printf("Passenger Username: %s\n",trips[paid_i].username);
      printf("Trip Id: %s\n",trips[paid_i].trip_id);
      printf("Departure date:%02d/%02d/%04d\n",trips[paid_i].departure_date.dd,trips[paid_i].departure_date.mm,
            trips[paid_i].departure_date.yyyy);
      if(trips[paid_i].trip_type==0){
         printf("Trip Type: One Way\n");
        }else{
          printf("Return date:%02d/%02d/%04d\n",trips[paid_i].return_date.dd,trips[paid_i].return_date.mm,
            trips[paid_i].return_date.yyyy);
            printf("Trip Type: Round Trip\n");
        }
        printf("Seat Type: %s\n", 
               trips[paid_i].seat_type == 0 ? "Deck" : 
               (trips[paid_i].seat_type == 1 ? "Aircraft Seat" : "Cabin"));
        printf("Car Included: %s\n", trips[paid_i].take_car ? "Yes" : "No");
        printf("Total Cost: %.2f€\n", trips[paid_i].full_cost);
        printf("Status: %s\n", trips[paid_i].status);
        printf("=========================================\n");

    
  } else {
        printf("Invalid choice! System accepts only 'RECEIPT' or 'INVOICE'.\n");
    }  
}   
    
                
