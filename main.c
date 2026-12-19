/*
 * ========================= File Description: =========================
 * Main function for the bank accounts software.
 * 
 * General questions about syntax and which functions are contained in which
 * libraries were done with Google Search engine.
 * 
 * Bank Users spreedsheets were created by chatGPT based on prompts. Designed
 * to test the program.
 * 
 * Resources:
 * Understanding and implementing a Hash Table (in C)
 * URL: https://www.youtube.com/watch?v=2Ti5yvumFTU&t=523s
 * 
 * The Computer Science Iceberg Explained (timestamp: 9:01 - 11:54)
 * URL: https://www.youtube.com/watch?v=H565avw-ufk
 * 
 * Implementing The Sha 256 Hashing Algorithm From Scratch (bit Level Operations)
 * URL: https://blog.lbenicio.dev/post/2026/03/14/implementing-the-sha-256-hashing-algorithm-from-scratch-bit-level-operations/
 * =====================================================================
**/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "user.h"
#include "account.h"
#include "menu.h"
#include "hash.h"

/*
 * Main function that takes a user file and an account file.
**/
int main(int argc, char **argv) {

    // Checks if exactly two arguments were put in.
    if(argc != 3) {
        printf("Error: you muster enter exactly 2 arguments\n");
        return 0;
    }

    // Random seed.
    srand(time(NULL));

    int num_users = 0;
    int num_accounts = 0;

    User *users = read_user_file(argv[1], &num_users);
    Account *accounts = read_account_file(argv[2], &num_accounts);

    // Tests to see if the file was uploaded.
    if(users == NULL || accounts == NULL) {
        printf("Failed to read users from file.\n");
        free(users);
        free(accounts);
        return 1;
    }

    // Empties hash table.
    init_hash_table();

    // Stores the users in the hash table.
    for(int i = 0; i < num_users; i++) {
        hash_insert(&users[i]);
    }

    // Stores the accounts in the ID hash table.
    for(int i = 0; i < num_accounts; i++) {
        hash_ID_insert(&accounts[i]);
    }

    // Attaches ussers 
    for(int i = 0; i < num_users; i++) {
        attach_account(&users[i]);
    }

    // Displays the menu that the user to interact with.
    display_menu(argv[2], accounts, num_accounts);

    // Closes files and frees data.
    free(users);
    free(accounts);

    return 0;
}