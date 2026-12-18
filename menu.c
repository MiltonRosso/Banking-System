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

    char menu_selection[3];
	
	// Dynamically alocated memory for when the user creates an account or opens and account.
	User *users = malloc(sizeof(User));
	Account *accounts = malloc(sizeof(Account));

    // Loops through initial prompt.
	while(1) {

    	// Initial prompt.
		printf("Login [l]\nCreate Account [c]\n\n");
		fgets(menu_selection, sizeof(menu_selection), stdin);
	
		// Verifies user entered a valid input.
		if(menu_selection[0] != 'l' && menu_selection[0] != 'L' && menu_selection[0] != 'c' && menu_selection[0] != 'C') {

			printf("You must enter an 'l' or a 'c' to continue.\n");
			continue;
		}

		// If the user decided to log into an existing account.
		if(menu_selection[0] == 'l' || menu_selection[0] == 'L') {

			// User enters their information.
			char username[MAX_NAME];
			char password[MAX_PASSWORD];

			// Loops through the login menu.
			while(1) {

				// Asks the user to input their username and password
				printf("Username: ");
				fgets(username, sizeof(username), stdin);

				printf("Password: ");
				fgets(password, sizeof(password), stdin);

				// Trims strings.
				str_trim(username);
				str_trim(password);

				// Verifies the user entered an existing username and password;
				if(verify_login(username, password) == true) {
				
					// Loops through menu selection.
					while(1) {
						char view_selection[3];

						// Asks the user if they want to see their bank accounts or account details.
						printf("What would you like to view:\n");
						printf("Account Details [d]\n");
						printf("View Accounts [b]\n");
						printf("Open Checking Account [c]\n");
						printf("Open Savings Account [s]\n");
						fgets(view_selection, sizeof(view_selection), stdin);

						// Shows account details.
						if(view_selection[0] == 'd' || view_selection[0] == 'D') {

							User *user = hash_lookup(username);

							// Prints all of the details of the user.
							printf("------------------------\n");
							printf("Username: %s\n", user->username);
							printf("Email: %s\n", user->email);
							printf("------------------------\n\n");

							// Reset the user selection.
							view_selection[0] = '\0';

							continue;
						}
				
						// Displays users accounts and their balance, and other details.
						else if(view_selection[0] == 'b' || view_selection[0] == 'B') {
							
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
								printf("--------------------------\n");

								// Prints the info.
								printf("------------ INFO --------\n");
								printf("Account Number: %s\n", current->account_number);
								printf("Routing Number: %s\n", current->routing_num);
								printf("-------------------------\n\n");

								// Points to next account.
								current = current->next_hash_account;
							}

							continue;
						} 

						// Opens a checking account
						else if(view_selection[0] == 'c' || view_selection[0] == 'C') {

							// Gets initial deposit from the user.
							char init_deposit[10];
							printf("Enter your initial deposit: \n");
							fgets(init_deposit, sizeof(init_deposit), stdin);

							char *dollar_amount = strtok(init_deposit, ".");
    						char *cent_amount = strtok(NULL, ".");

							// Converts input to an integer.
							int int_dollar_amount = atoi(dollar_amount);
							int int_cent_amount = atoi(cent_amount);

							int deposit = int_dollar_amount * 100 + int_cent_amount;

							// Pointer to user struct.
							User *user = hash_lookup(username);

							// Opens new account of user with initial depoit.
							Account* new_account = realloc(accounts, sizeof(Account));
							new_account = open_checking_account(deposit, user);

							// Loops back to menu options.
							printf("You opened a new checking account.\n");
							continue;
						}

						// Opens a savings account
						else if(view_selection[0] == 's' || view_selection[0] == 'S') {
							
							// Gets initial deposit from the user.
							char init_deposit[10];
							printf("Enter your initial deposit: \n");
							fgets(init_deposit, sizeof(init_deposit), stdin);

							char *dollar_amount = strtok(init_deposit, ".");
    						char *cent_amount = strtok(NULL, ".");

							// Converts input to an integer.
							int int_dollar_amount = atoi(dollar_amount);
							int int_cent_amount = atoi(cent_amount);

							int deposit = int_dollar_amount * 100 + int_cent_amount;

							// Pointer to user struct.
							User *user = hash_lookup(username);

							int num_accounts = 1;

							// Opens new account of user with initial depoit.
							Account *new_account = realloc(accounts, sizeof(Account) * num_accounts);
							new_account = open_savings_account(deposit, user);

							// Loops back to menu options.
							printf("You opened a new saving account.\n");
							continue;
						}
				
						// If view_selection input was invalid.
						printf("ERROR: Invalid input.\n\n");
						continue;
					}
				}

				// If the username or password don't match.
				printf("ERROR: Username or Password invalid.\n\n");
				continue;
			}
		}

		// If user decided to make a new account.
		if(menu_selection[0] == 'c' || menu_selection[0] == 'C') {

			// If the user decides to create a new account.
			while(1) {

				// Stores users input for desired info.
				char user_username[MAX_NAME];
				char user_email[MAX_EMAIL];
				char user_password[MAX_PASSWORD];

				printf("Create a new account.\nUsername: ");
				fgets(user_username, sizeof(user_username), stdin);
				printf("\nEmail: ");
				fgets(user_email, sizeof(user_email), stdin);
				printf("\nPassword: ");
				fgets(user_password, sizeof(user_password), stdin);

	        	// Checks that all columns exist.
    	    	if(user_username == NULL || user_email == NULL || user_password == NULL) {
        		    printf("ERROR: Fields left blank.\n");
    	        	continue;
		        }

		        // Checks field sizes.
    		    if(strlen(user_username) >= MAX_NAME || strlen(user_email) >= MAX_EMAIL || strlen(user_password) >= MAX_PASSWORD) {
        	    	printf("ERROR: Username or Password too long.\n");
					continue;
        		}

				int num_users = 1;

				// Creates new user and stores in pointer.
				User *new_user = realloc(users, sizeof(User) * num_users);
				new_user = sign_up(user_username, user_email, user_password);

				printf("Congradulations! You've made an account with us. Now you can login.\n");

				break;
			}
		}

		// Loops back to login menu.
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