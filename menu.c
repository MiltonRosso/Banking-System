/* 
 * ========================= File Description: =========================
 * Contains functions which are responsible for the interface that the
 * user interacts with, as well as the backend that verifies information.
 * Such as verifying the login information or allowing the user to make
 * a new account.
 * =====================================================================
**/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "menu.h"
#include "user.h"
#include "hash.h"

/*
 * The menu is what the user intteracts with.
**/
void display_menu() {
	
	// Dynamically alocated memory for when the user creates an account or opens and account.
	User *users = malloc(sizeof(User));
	Account *accounts = malloc(sizeof(Account));

	// User enters their information.
	char username[MAX_NAME];
	char password[MAX_PASSWORD];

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

				// User input.
				char menu_selection[3];

				// Asks the user if they want to see their bank accounts or account details.
				printf("What would you like to see:\n");
				printf("User Details [u]\n");
				printf("View Accounts [a]\n");

				// Scanf is used for input here to avoid whitesapce.
				scanf("%s", menu_selection);
				printf("\n");
				
				//fgets(menu_selection, sizeof(menu_selection), stdin);
				//printf("\n");

				// Trims menu selection.
				str_trim(menu_selection);

				// Shows account details.
				if(menu_selection[0] == 'u' || menu_selection[0] == 'U') {

					User *user = hash_lookup(username);

					// Prints all of the details of the user.
					printf("------------------------\n");
					printf("Username: %s\n", user->username);
					printf("Email: %s\n", user->email);
					printf("------------------------\n\n");

					// Reset the user selection.
					menu_selection[0] = '\0';

					continue;
				}
				
				// Displays users accounts and their balance, and other details.
				else if(menu_selection[0] == 'a' || menu_selection[0] == 'A') {
							
					User *user = hash_lookup(username);

					// Initiates to first account.
					Account *current = user->account;

					// Prints details of all accounts.
					while(current != NULL) {
							
						// Prints the balance.
						printf("-------- BALANCE --------\n");
						print_balance(current->balance);
						printf("Interest Earned This Month\n");
						print_balance(current->interest_this_month);
						printf("\n");

						// Prints the Fees.
						printf("--------- FEES ----------\nATM Fee: ");
						print_rate(current->ATM_fee);
						printf("Overdraft Fee: \n");
						print_rate(current->overdraft_fee);
						printf("Monthly Maintenance Fee: \n");
						print_rate(current->monthly_maintenance_fee);
						printf("Interest Rate: \n");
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

					continue;
				} 
				
				// Takes user to the menu.
				else {
				
					// If view_selection input was invalid.
					printf("ERROR: Invalid input.\n\n");
					continue;
				}
			}
		}

		// If the username or password don't match.
		printf("ERROR: Username or Password invalid.\n\n");
		continue;
	}
}

/*
 * Checks to see if the username matches an existing password in the
 * database.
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