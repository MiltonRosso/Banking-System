/* 
 * ========================= File Description: =========================
 * Contains functions which are responsible for the creation of hash
 * tables. So creating a table, initializing it, as well as select,
 * deleted and pull data from the hash table.
 * =====================================================================
**/

#include <stdio.h>
#include<stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "hash.h"
#include "user.h"
#include "account.h"

// Hash tables
User* hash_table[TABLE_SIZE];
Account* ID_hash_table[TABLE_SIZE];

/*
 * From scratch implimentation of the MurmurHash3 function.
**/
unsigned int murmur_hash3() {

    // Seperate input into blocks of four bytes.
    unsigned int hash_value = 0;

    // Multiply by a constant.


    // Change bit posiions by ritating to the left.


    // Multiply by another constant.


    // XOR into running hash.


    return hash_value;
}



/*
 * Hash function
**/
unsigned int hash(char *str) {

    // Randomizes the input.
    int length = strnlen(str, MAX_NAME);
    unsigned int hash_value = 0;

    for(int i = 0; i < length; i++) {
        hash_value += str[i];
        hash_value *= 31 * i + 1;
        hash_value = (hash_value * str[i]) % TABLE_SIZE;
    }

    return hash_value;
}

/*
 * Empties the hash table.
**/
void init_hash_table() {
    for(int i = 0; i < TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }
}

/*
 * Prints hash table in order of indexes.
**/
void print_table() {

    for(int i = 0; i < TABLE_SIZE; i++) {
        
        // Prints all empty slots
        if(hash_table[i] == NULL) {
            printf("\t%i\t----\n", i);
        }

        // Prints all taken slots
        else {
            printf("\t%i\t%s\n", i, hash_table[i]->username);
        }
    }
}

/*
 * Puts a user into the nearest empty slot in the hash table
 * using the linear probing method.
**/
bool hash_insert(User *ptr) {

    // Checks to see if the input points to anything.
    if(ptr == NULL) {
        return false;
    }

    // Sets starting point at hash location.
    int index = hash(ptr->username);

    for(int i = 0; i < TABLE_SIZE; i++) {
        
        int try = (i + index) % TABLE_SIZE;

        if(hash_table[try] == NULL) {
            hash_table[try] = ptr;
            return true;
        }
    }

    return false;
}

/*
 * Removes a user from the hash table.
**/
User* hash_delete(char *str) {

    // Sets first iteration to index of hashed str.
    int index = hash(str);

    for(int i = 0; i < TABLE_SIZE; i++) {

        int try = (i + index) % TABLE_SIZE;

        if(hash_table[try] != NULL && strcmp(hash_table[try]->username, str) == 0) {
            User *temp_user = hash_table[try];
            hash_table[try] = NULL;
            return temp_user;
        }
    }

    return NULL;
}

/*
 * Finds a user by their username.
**/
User* hash_lookup(char *str) {

    // Sets first iteration to index of hashed str.
    int index = hash(str);

    for(int i = 0; i < TABLE_SIZE; i++) {

        int try = (i + index) % TABLE_SIZE;

        if(hash_table[try] != NULL && strcmp(hash_table[try]->username, str) == 0) {
            return hash_table[try];
        }
    }
    
    return NULL;
}

/*
 * Empties the ID hash table.
**/
void init_ID_hash_table() {
    for(int i = 0; i < TABLE_SIZE; i++) {
        ID_hash_table[i] = NULL;
    }
}

/*
 * Prints hash ID table in order of indexes.
**/
void print_ID_table() {

    for(int i = 0; i < TABLE_SIZE; i++) {
        
        // Prints all empty slots
        if(ID_hash_table[i] == NULL) {
            printf("\t%i\t----\n", i);
        }

        // Prints all taken slots
        else {
            printf("\t%i\t%s\n", i, ID_hash_table[i]->user_ID);
        }
    }
}

/*
 * Takes an account and hashes its ID, putting a pointer stores a
 * pointer to the account at that index in the hash table.
**/
bool hash_ID_insert(Account* account) {

    // Checks to see if account exists.
    if(account == NULL) {
        return false;        
    }

    // Checks to see if ID is empty.
    if(account->user_ID[0] == '\0') {
        return false;
    }
    
    // Checks to see if ID is of proper length.
    if(sizeof(account->user_ID) / sizeof(char) != ID_LENGTH + 1) {
        return false;
    }

    // Sets starting point at hash location.
    int index = hash(account->user_ID);

    // Links account to existing chain.
    account->next_hash_account = ID_hash_table[index];

    // Makes account the first element in the chain.
    ID_hash_table[index] = account;
    
    return true;
}

/*
 * Removes a account from the table basd on its number.
**/
Account* hash_ID_delete(char *str) {

    // Checks for invalid input.
    if(str == NULL) {
        return NULL;
    }

    // Gets hash index.
    int index = hash(str);

    // Starts at the beginning of the chain.
    Account *current = ID_hash_table[index];
    Account *previous = NULL;

    // Searches the linked chain.
    while(current != NULL) {

        if(strcmp(current->user_ID, str) == 0) {

            // If account is the first element.
            if(previous == NULL) {
                ID_hash_table[index] = current->next_hash_account;
            }

            // If account is somewhere else in the chain.
            else {
                previous->next_hash_account = current->next_hash_account;
            }

            // Disconnects deleted account from chain.
            current->next_hash_account = NULL;

            return current;
        }

        previous = current;
        current = current->next_hash_account;
    }

    return NULL;
}

/*
 * Finds an account by its ID.
**/
Account* hash_ID_lookup(char *str) {

    // Checks to see if input exists.
    if(str == NULL) {
        return NULL;
    }

    int index = hash(str);

    // Starts at the beginning of the chain.
    Account *current = ID_hash_table[index];

    // Iterates through the linked chain.
    while(current != NULL) {

        if(strcmp(current->user_ID, str) == 0) {
            return current;
        }

        current = current->next_hash_account;
    }

    return NULL;
}