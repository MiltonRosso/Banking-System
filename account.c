/* 
 * ========================= File Description: =========================
 * Contains functions which are responsible for the creation of new 
 * accounts into the database. Either through bulk import of
 * spreadsheets, or through the creation of an individual new_account-> Also
 * performs transactions, activaes fees and compounds interest.
 * =====================================================================
**/

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include "account.h"
#include "user.h"

/*
 * Prints the current balance from the 1000 format to the $10.00 format.
**/
void print_balance(int balance) {
    int dollar_amount = balance / 100;
    int cent_amount = balance % 100;
    printf("$%d.%02d\n", dollar_amount, cent_amount);
}

/*
 * Converts a string to a percentage and prints it.
**/
void print_rate(int rate) {
    int decimal = rate % 100;
    int integer = rate/ 100;
    printf("%d.%d%%\n", integer, decimal);
}

/*
 * Handles withdraws and deposits of money for accounts.
**/
void withdraw(Account *account, int withdraw_request) {
    account->balance -= withdraw_request;
}

void deposit(Account *account, int deposit_amount) {
    account->balance += deposit_amount;
}

/*
 * Functions that acivate a fee, reducing the balance of an
 * new_account->
**/
void overdraft_fee(Account *account, int fee) {
    account->balance -= fee;
}

void ATM_fee(Account *account, int fee) {
    account->balance -= fee;
}

void monthly_maintenance_fee(Account *account, int fee) {
    account->balance -= fee;
}

/*
 * Compound interest based on its current rate.
**/
void compound_interest(Account *account, int compound_frequency) {
    int interest = (account->rate * account->balance) / (compound_frequency * 10000);
    account->balance = account->balance + interest;
    account->interest_this_month = interest;
}

/*
 * Prints the interest earned from the 1000 format to the $10.00 format.
**/
void print_interest_earned(int interest) {
    int dollar_amount = interest / 100;
    int cent_amount = interest % 100;
    printf("$%d.%d", dollar_amount, cent_amount);
}

/*
 * Takes all the details needed to make a Account and then Adds a Account
 * to an array of Accounts.
**/
Account* add_account(Account *account) {

    // See if the argument points to anything.
    if(account == NULL) {
        return NULL;
    }

    // Dynamically allocates memory for the new_Account->
    Account *new_account = malloc(sizeof(Account));

    // Verifies memory was allocated.
    if(new_account == NULL) {
        return NULL;
    }

    // Stores a copy of the original new_Account->
    *new_account = *account;

    // Resets the directional pointers.
    new_account->next_hash_account = NULL;
    new_account->next_user_account = NULL;

    return new_account;
}

/*
 * Reads a file containing infomration about Accounts and stores it in a
 * dynamically alocated array of Accounts.
**/
Account* read_account_file(char *account_info, int *num_accounts) {

    // Checks arguments.
    if(account_info == NULL || num_accounts == NULL) {
        return NULL;
    }

    // Initialize the number of Accounts.
    *num_accounts = 0;

    // Opens file in read mode.
    FILE *file = fopen(account_info, "r");

    // Checks to see if the file opened.
    if(file == NULL) {
        return NULL;
    }

    // Dynamically allocates initial memory.
    int capacity = 1;
    int num_of_accounts = 0;

    Account *accounts = malloc(sizeof(Account) * capacity);

    // Checks to see if Accounts points to anything.
    if(accounts == NULL) {
        fclose(file);
        return NULL;
    }

    // Stores content of each line of the file.
    char buffer[1024];

    // Reads and discards CSV header.
    if(fgets(buffer, sizeof(buffer), file) == NULL) {
        free(accounts);
        fclose(file);
        return NULL;
    }

    // Goes through entire file.
    while(fgets(buffer, sizeof(buffer), file) != NULL) {

        // Removes all newline and carriage return from file.
        buffer[strcspn(buffer, "\r\n")] = '\0';

        // Seperates the columns.
        char *account_number = strtok(buffer, ",");
        char *routing_num = strtok(NULL, ",");
        char *balance = strtok(NULL, ",");
        char *ID = strtok(NULL, ",");
        char *account_type = strtok(NULL, ",");
        char *overdraft_fee = strtok(NULL, ",");
        char *ATM_fee = strtok(NULL, ",");
        char *monthly_maintenance_fee = strtok(NULL, ",");
        char *interest_this_month = strtok(NULL, ",");
        char *rate = strtok(NULL, ",");

        // Checks that all columns exist.
        if(account_number == NULL || balance == NULL || ID == NULL ||
           account_type == NULL || routing_num == NULL || overdraft_fee == NULL ||
           ATM_fee == NULL || monthly_maintenance_fee == NULL ||
           interest_this_month == NULL || rate == NULL) {

            free(accounts);
            fclose(file);
            return NULL;
        }

        // Checks field sizes.
        if(strlen(ID) != ID_LENGTH || strlen(account_number) != ACCOUNT_NUM) {
            free(accounts);
            fclose(file);
            return NULL;
        }

        // Reallocates memory as needed.
        if(num_of_accounts == capacity) {

            int new_capacity = capacity * 2;

            Account *temp = realloc(accounts, new_capacity * sizeof(Account));

            // Checks if memory was reallocated.
            if(temp == NULL) {
                free(accounts);
                fclose(file);
                return NULL;
            }

            accounts = temp;
            capacity = new_capacity;
        }

        // Creates an empty new_Account->
        Account temp_account = {0};

        // Stores values in temp new_account->
        strcpy(temp_account.account_number, account_number);
        strcpy(temp_account.user_ID, ID);
        strcpy(temp_account.routing_num, routing_num);

        // Converts balance and fees to an int and stores in temp new_account->
        int int_balance = (int)strtol(balance, NULL, 10);
        int int_overdraft_fee = (int)strtol(overdraft_fee, NULL, 10);
        int int_ATM_fee = (int)strtol(ATM_fee, NULL, 10);
        int int_interest_this_month = (int)strtol(interest_this_month, NULL, 10);
        int int_rate = (int)strtol(rate, NULL, 10);

        temp_account.balance = int_balance;
        temp_account.overdraft_fee = int_overdraft_fee;
        temp_account.ATM_fee = int_ATM_fee;
        temp_account.interest_this_month = int_interest_this_month;
        temp_account.rate = int_rate;

        // Stores the first letter of account type in temp acocunt.
        char first_letter = account_type[0];
        temp_account.account_type = first_letter;

        temp_account.next_hash_account = NULL;
        temp_account.next_user_account = NULL;

        // Stores temp Account in array.
        accounts[num_of_accounts] = temp_account;

        num_of_accounts++;

    }

    fclose(file);

    *num_accounts = num_of_accounts;

    if(num_of_accounts == 0) {
        free(accounts);
        return NULL;
    }

    return accounts;
}

/*
 * Randomly generates an account number
**/
char* gen_account_num() {

	// Allocate memeory for the number
	char *account_num = malloc(ACCOUNT_NUM + 1);

    // Checks to see if malloc didn't worked.
    if(account_num == NULL) {
        return NULL;
    }

    // Initializes first digit to 1.
    account_num[0] = '1';

	// Randomly fills account number.
	for(int i = 1; i < ACCOUNT_NUM - 1; i++) {
		account_num[i] = '0' + rand() % 10;
	}

    account_num[ACCOUNT_NUM] = '\0';

	return account_num;
}

/*
 * Creates a new checking account and attaches it to the user who opened it.
**/
Account* open_checking_account(int init_deposit, User* user) {

    // Checks input.
    if(user == NULL) {
        return NULL;
    }

	// Inititate with an empty new_account.
	Account *new_account = malloc(sizeof(Account));

    // Checks if malloc worked.
    if(new_account == NULL) {
        return NULL;
    }

    // Checks if account number was generated.
    char *account_num = gen_account_num();

    if(account_num == NULL) {
        free(new_account);
        return NULL;
    }

	// Stores the new users info in the user struct.
	strcpy(new_account->account_number, gen_account_num());
	free(account_num);
    
    strcpy(new_account->routing_num, ROUTING_NUM);
	strcpy(new_account->user_ID, user->user_ID);

	new_account->account_type = 'c';
    new_account->overdraft_fee = 1500;
    new_account->ATM_fee = 500;
    new_account->monthly_maintenance_fee = 300;
    new_account->interest_this_month = 0;
    new_account->rate = 15;
    new_account->balance = init_deposit;
    new_account->next_user_account = user->account;

    // Attaches the account to the current user.
    user->account = NULL;
    user->account = new_account;

    return new_account;
}

/*
 * Creates a new saving account and attaches it to the user who opened it.
**/
Account* open_savings_account(int init_deposit, User* user) {

    // Checks input.
    if(user == NULL) {
        return NULL;
    }

	// Inititate with an empty new_account.
	Account *new_account = malloc(sizeof(Account));

    // Checks if malloc worked.
    if(new_account == NULL) {
        return NULL;
    }

    // Checks if account number was generated.
    char *account_num = gen_account_num();

    if(account_num == NULL) {
        free(new_account);
        return NULL;
    }

	// Stores the new users info in the user struct.
	strcpy(new_account->account_number, gen_account_num());
	free(account_num);
    
    strcpy(new_account->routing_num, ROUTING_NUM);
	strcpy(new_account->user_ID, user->user_ID);

	new_account->account_type = 's';
    new_account->overdraft_fee = 1500;
    new_account->ATM_fee = 500;
    new_account->monthly_maintenance_fee = 300;
    new_account->interest_this_month = 0;
    new_account->rate = 300;
    new_account->balance = init_deposit;
    new_account->next_user_account = user->account;

    // Attaches the account to the current user.
    user->account = NULL;
    user->account = new_account;

    return new_account;
}