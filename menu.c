/* 
 * ========================= File Description: =========================
 * Contains functions which are responsible for the interface that the
 * user interacts with, as well as the backend that verifies information.
 * Such as verifying the login information or allowing the user to make
 * a new account.
 * =====================================================================
**/


#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "account.h"
#include "user.h"
#include "hash.h"

/*
 * The menu is what the user intteracts with. The arguements are a
 * file, an aray of account structs, and the number of accounts in
 * the array, stored as an integer.
**/
void display_menu(char *account_filename, Account *accounts, int num_accounts) {

	// Stores users input.
	char username[MAX_NAME + 1];
	char password[MAX_PASSWORD + 1];
	char menu_selection[3];

	// Loops through the login menu.
	while(1) {

		printf("Enter your username and password\n");

		// Asks the user to input their username and password
		printf("Username: ");
		fgets(username, sizeof(username), stdin);

		printf("Password: ");
		fgets(password, sizeof(password), stdin);
		printf("=============================\n");

		// Trims strings.
		str_trim(username);
		str_trim(password);

		// Verifies the user entered an existing username and password;
		if(verify_login(username, password) == true) {
				
			// Loops through menu selection.
			while(1) {

				

				// Asks the user if they want to see their bank accounts or account details.
				printf("What would you like to do:\n");
				printf("User Details [u]\n");
				printf("View Accounts [a]\n");
				printf("Make a Deposit [d]\n");
				printf("Back to login [l]\n");
				printf("Quit [q]\n");

				// Scanf is used for input here to avoid whitesapce.
				scanf("%2s", menu_selection);
				printf("\n");

				// Trims menu selection.
				str_trim(menu_selection);

				// Shows account details.
				if(menu_selection[0] == 'u' || menu_selection[0] == 'U') {

					User *temp = hash_lookup(username);

					// Prints all of the details of the user.
					printf("------------------------\n");
					printf("Username: %s\n", temp->username);
					printf("Email: %s\n", temp->email);
					printf("------------------------\n\n");

					// Reset the user selection.
					menu_selection[0] = '\0';

					continue;
				}
				
				// Displays users accounts and their balance, and other details.
				else if(menu_selection[0] == 'a' || menu_selection[0] == 'A') {
							
					// Displays all accounts of the user.
					User *temp = hash_lookup(username);
					view_accounts(temp);

					// Takes user back to menu.
					continue;
				}

				// Makes a deposite
				else if(menu_selection[0] == 'd' || menu_selection[0] == 'D') {
					
					// stores user input.
					char account_num[ACCOUNT_NUM + 1];
					char deposit_cents[100];
					
					User *temp = hash_lookup(username);
					Account *current = temp->account;

					// Takes user input.
					printf("Enter Account Number: ");
					scanf("%11s", account_num);
					printf("Enter Deposit (ex. 10.50): ");
					scanf("%s", deposit_cents);

					// Trims strings of whitespace.
					str_trim(account_num);
					str_trim(deposit_cents);

					// Converts deposit to an integer.
					char *dollar_amount = strtok(deposit_cents, ".");
					char *cent_amount = strtok(NULL, ".");

					// Checks for wrong inputs.
					if(cent_amount == NULL || dollar_amount == NULL) {
						printf("ERROR: invalid input.\n\n");
						continue;
					}

					int int_dollar_amount = strtol(dollar_amount, NULL, 10);
					int int_cent_amount = strtol(cent_amount, NULL, 10);

					int int_deposit = (int_dollar_amount * 100) + int_cent_amount;

					// Finds correct account.
					while(current != NULL) {

						if(strcmp(current->account_number, account_num) == 0) {
							break;
						}

						current = current->next_account;
					}

					// Updates account balance.
   					deposit(current, int_deposit);

				    // Saves the updated accounts.
				    if(write_account_file(account_filename, accounts, num_accounts)) {

			        	printf("\nDeposit successful!\n");
			    	    printf("New balance: ");
				        print_money(current->balance);
				        printf("\n");

				    } else {

				        printf("ERROR: Could not save account information.\n\n");
				    }
				}

				// Brings the user back to the login page.
				else if(menu_selection[0] == 'l' || menu_selection[0] == 'L') {
					break;
				}

				// Gets the user out of the menu.
				else if(menu_selection[0] == 'q' || menu_selection[0] == 'Q') {
					return;
				}
				
				// Takes user to the menu.
				else {
				
					// If view_selection input was invalid.
					printf("ERROR: Invalid input.\n\n");
					continue;
				}
			}
		}
		
		// If invalid username or password was entered.
		else {

			printf("ERROR: Username or Password invalid.\n\n");
			continue;
		}

		continue;
	}
}

/*
 * Checks to see if the username matches an existing password in the
 * database. Takes a username and password, returning true if they
 * match a single user struct in the hash table.
**/
bool verify_login(char *username, char *password) {
	
	User *user = hash_lookup(username);
	
	if(user != NULL) {
		if(strcmp(user->password, password) == 0) {
			return true;
		}
	}

	return false;
}

/*
 * Displays all accounts of a specific user.
**/
void view_accounts(User *user) {

	// Initiates to first account.
	Account *current = user->account;

	// Checks if current is NULL.
	if(current == NULL) {
		return;
	}

	// Prints details of all accounts.
	while(current != NULL) {
							
		// Prints the balance.
		printf("-------- BALANCE --------\n");
		print_money(current->balance);
		printf("Interest Earned This Month\n");
		print_money(current->interest_this_month);

		// Prints the Fees.
		printf("--------- FEES ----------\nATM Fee: ");
		print_money(current->ATM_fee);
		printf("Overdraft Fee: ");
		print_money(current->overdraft_fee);
		printf("Monthly Maintenance Fee: ");
		print_money(current->monthly_maintenance_fee);
		printf("Interest Rate: ");
		print_rate(current->rate);

		// Prints the info.
		printf("------------ INFO --------\n");
		if(current->account_type == 'c') {
			printf("Account Type: Checking Account\n");
		} else if(current->account_type == 's') {
			printf("Account Type: Savings Account\n");
		}
		printf("Account Number: %s\n", current->account_number);
		printf("Routing Number: %s\n", current->routing_num);
		printf("-------------------------\n\n");

		// Points to next account.
		current = current->next_account;
	}
}