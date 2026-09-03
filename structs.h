#ifndef STRUCTS_H
#define STRUCTS_H

#define MAX_USERS 30 //Μέχρι πόσοι πελάτες μπορούν να ταξιδέψουν
#define MAX_TRIPS 50 //Μέχρι πόσα ταξίδια μπορεί να κάνει κάθε πελάτης


// Απαραίτητες δομές
typedef struct date {
    int dd; //Μέρα
    int mm;  //Μήνας
    int yyyy;  //Έτος
}Date;

struct user {
    char name[20]; //'Ονομα
    char surname[20]; //Επίθετο
    int  age;        //Ηλικία
    char card_number[16];  //Αριθμός εισητηρίου
    int university_student;  //1 αν ο χρήστης είναι φοιτητής, 0 αν δεν είναι
    char username[20];  //Όνομα χρήστη για τη μετέπειτα σύνδεση στο σύστημα 
    char password[20];   //Κωδικός χρήστη για τη μετέπειτα σύνδεση στο σύστημα
};

typedef struct route {
    char port[30];  //Λιμάνι
    char code[4];  //Κωδικός Λιμανιού
    double  deck;     //Κόστος Καταστρώματος
    double aircraft_type;  //Κόστος Αεροπορικής θέσης
    double cabin;  //Κόστος Καμπίνας
    double car;    //Κόστος Αυτοκινήτου
    
}Route;

struct booked_trip{
    char username[20];             //Username επιβάτη
    char trip_id[50];             //Μοναδικό αναγνωριστικό ταξιδιού
    float  full_cost;            //Συνολικό κόστος ταξιδιού
    struct date departure_date; //Ημερομηνία αρχικού ταξιδιού
    struct date return_date;   //Ημερομηνία ταξιδιου επιστροφής
    int  trip_type;           //Τυπος ταξιδιού (1 για μονή διαδρομή,2 για μετ'επιστροφής)
    int  seat_type;          //Τύπος θέσης (1 για κατάστρωμα,2 για αεροπορικού τύπου,3 για καμπίνα)    
    int  take_car;          //Μεταφορά Αυτοκινήτου(0 για τη μη μεταφφορά,1 για τη μεταφορά)
    char status[30];       //Κατάσταση
    
};



#endif