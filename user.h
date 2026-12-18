#ifndef USER_H
#define USER_H
#include "account.h"

// The maximum number of characters a user can have in their data.
#define MAX_NAME 16
#define MAX_EMAIL 64
#define MAX_PASSWORD 8
#define ID_LENGTH 12

// Defines a user struct.
typedef struct User User;

struct User {
    char username[MAX_NAME];
    char email[MAX_EMAIL];
    char password[MAX_PASSWORD];
    
    char user_ID[ID_LENGTH + 1];

    Account *account;
};

// Defines the functions.
User* add_user(User *user);
User* sign_up(char *username, char *email, char *password);
User* read_user_file(char *user_info, int *num_users);
char* str_trim(char *str);
void attach_account(User* user);
char* gen_ID();

#endif