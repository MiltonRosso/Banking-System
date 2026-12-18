#ifndef MENU_H
#define MENU_H
#include "user.h"

void display_menu();
void login_username(char *username);
void login_password(char *password);
bool verify_login(char *username, char *password);

#endif