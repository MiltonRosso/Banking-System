#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include "account.h"
#include "user.h"
#include "hash.h"

int main(int argc, char **argv) {

    if(argc != 3) {
        printf("Usage: ./tester <filename>\n");
        return 1;
    }

    int num_users = 0;
    int num_accounts = 0;

    Account *accounts = read_account_file(argv[1], &num_accounts);
    User *users = read_user_file(argv[2], &num_users);

    if(accounts == NULL || users == NULL) {
        printf("Failed to read users or accounts from file.\n");
        return 1;
    }

    printf("You printed %d accounts.\n", num_accounts);
    printf("You printed %d users.\n", num_users);

    init_hash_table();
    init_ID_hash_table();

    for(int i = 0; i < num_accounts; i++) {
        hash_ID_insert(&accounts[i]);
    }

    for(int i = 0; i < num_users; i++) {
        hash_insert(&users[i]);
    }

    printf("Users:\n");
    print_table();
    printf("\nAccounts:\n");
    print_ID_table();

    for(int i = 0; i < num_users; i++) {
        attach_account(&users[i]);
        printf("Account Number: %s\n", users[i].account->account_number);
    }

    free(accounts);
    
    return 0;
}