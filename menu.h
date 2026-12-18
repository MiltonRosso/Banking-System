#ifndef MENU_H
#define MENU_H
#include "user.h"

void display_menu(char *account_filename, Account *accounts, int num_accounts);
bool verify_login(char *username, char *password);
void view_accounts(User *user);

#endif