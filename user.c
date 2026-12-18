/* 
 * ========================= File Description: =========================
 * Contains functions which are responsible for the creation of new 
 * users into the database. Either through bulk import of spreadsheets,
 * or through the creation of an individual user.
 * =====================================================================
**/


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "user.h"
#include "account.h"
#include "hash.h"

/*
 * Reallocs
**/
User* add_user(User *user) {

    // See if the argument points to anything.
    if(user == NULL) {
        return NULL;
    }

    // Dynamically allocates memory for the user.
    User *new_user = malloc(sizeof(User));

    // Verifies memory was allocated.
    if(new_user == NULL) {
        return NULL;
    }

    // Stores a copy of the original user.
    *new_user = *user;

    // Resets the directional pointer.
    new_user->account = NULL;

    return new_user;
}

/*
 * Add a new user to the database from scratch. Use with function
 * add_user to complete this operation.
**/
User* sign_up(char *username, char *email, char *password) {
	
	// Inititate with an empty user.
	User user = {0};

	// Stores the new users info in the user struct.
	strcpy(user.username, username);
	strcpy(user.email, email);
	strcpy(user.password, password);
	strcpy(user.user_ID, gen_ID());

	// Create and return pointer to new user.
	User *new_user = &user;

	return new_user;
}

/*
 * Reads a file containing infomration about users and stores it in a
 * dynamically alocated array of users.
**/

User* read_user_file(char *user_info, int *num_users) {

    // Checks arguments.
    if(user_info == NULL) {
        return NULL;
    }

    // Initialize the number of users.
    *num_users = 0;

    // Opens file in read mode.
    FILE *file = fopen(user_info, "r");

    // Checks to see if the file opened.
    if(file == NULL) {
        return NULL;
    }

    // Dynamically allocates initial memory.
    int capacity = 1;
    int num_of_users = 0;

    User *users = malloc(sizeof(User) * capacity);

    // Checks to see if users points to anything.
    if(users == NULL) {
        fclose(file);
        return NULL;
    }

    // Stores content of each line of the file.
    char buffer[1024];

    // Reads and discards CSV header.
    if(fgets(buffer, sizeof(buffer), file) == NULL) {
        free(users);
        fclose(file);
        return NULL;
    }

    // Goes through entire file.
    while(fgets(buffer, sizeof(buffer), file) != NULL) {

        // Removes all newline and carriage return from file.
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Seperates the columns.
        char *username = strtok(buffer, ",");
        char *email = strtok(NULL, ",");
        char *password = strtok(NULL, ",");
        char *ID = strtok(NULL, ",");

        // Checks that all columns exist.
        if(username == NULL || email == NULL || password == NULL || ID == NULL) {
            free(users);
            fclose(file);
            return NULL;
        }

        // Checks field sizes.
        if(strlen(username) >= MAX_NAME || strlen(email) >= MAX_EMAIL || strlen(password) >= MAX_PASSWORD || strlen(ID) != ID_LENGTH) {
            free(users);
            fclose(file);
            return NULL;
        }

        // Reallocates memory as needed.
        if(num_of_users == capacity) {

            int new_capacity = capacity * 2;

            User *temp = realloc(users, new_capacity * sizeof(User));

            // Checks if memory was reallocated.
            if(temp == NULL) {
                free(users);
                fclose(file);
                return NULL;
            }

            users = temp;
            capacity = new_capacity;
        }

        // Creates an empty user.
        User temp_user = {0};

        // Stores values in temp user.
        strcpy(temp_user.username, username);
        strcpy(temp_user.email, email);
        strcpy(temp_user.password, password);
        strcpy(temp_user.user_ID, ID);

        temp_user.account = NULL;

        // Stores temp user in array.
        users[num_of_users] = temp_user;

        num_of_users++;
    }

    fclose(file);

    *num_users = num_of_users;

    if(num_of_users == 0) {
        free(users);
        return NULL;
    }

    return users;
}

/*
 * Attaches a user to all accounts that share their ID.
**/
void attach_account(User* user) {

    // Stores the user ID as index.
    int index = hash(user->user_ID);

    Account* account = ID_hash_table[index];

    // Links user their accounts.
    user->account = account;
}

/*
 * Removes whitespace from the beginning and end of a string. Then returns
 * the trimmed string.
**/
char* str_trim(char *str) {

    // Checks to see if str is empty.
    if(str == NULL) {
        return NULL;
    }

    // Checks for and removes spaces at the beginning of the str.
    while(isspace((unsigned char) * str)) {
        str++;
    }

    // Checks for and removes spaces at the end of the str.
    char *end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char) * end)) {
        end--;
    }

    // Locks in the size of the modified str and then returns it.
    *(end + 1) = '\0';
    return str;
}

/*
 * Generates a unique ID. Does not attach ID to a user.
**/
char* gen_ID() {

	// Allocate memeory for the ID
	char *ID = malloc(sizeof(char) * ID_LENGTH);

    // Random number generator.
    srand(time(NULL));
    int rand_num = rand() % 10;
    char ran_char_num = (char)rand_num;

    // Initializes first digit to 1.
    ID[0] = '1';

	// Fills the ID with numbers.
	for(int i = 1; i < ID_LENGTH - 1; i++) {
		ID[i] = ran_char_num;
	}

    // Free memory.
    free(ID);

	return ID;
}