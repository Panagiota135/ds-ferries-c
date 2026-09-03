#ifndef ADMIN_H
#define ADMIN_H

#include "structs.h"

//Δηλώσεις συναρτήσεων admin dashboard//
int check_login(char username[],char password[],struct user users[], int user_count);
void admin_login(struct user users[],int *user_count);
int username_exists(struct user users[],int user_count,char input_username[]);
void create_new_passenger(struct user user[],int *user_count);
void change_passenger_credentials(struct user users[],int user_count);

#endif
