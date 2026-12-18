#ifndef HASH_H
#define HASH_H
#include "user.h"
#include "account.h"

// Hash table size
#define TABLE_SIZE 100000

// MurmurHash3 constants.
#define FIRST_MULTIPLY 0xcc9e2d51
#define SECOND_MULTIPLY 0x1b873593
#define MORE_MULTIPLY 5
#define Rotate_15 15
#define Rotate_13 13

typedef struct User User;
typedef struct Account Account;

// Hash tables
extern User* hash_table[TABLE_SIZE];
extern Account* ID_hash_table[TABLE_SIZE];

// Hash functions
unsigned int hash(char *username);
void init_hash_table();
bool hash_insert(User *ptr);
User* hash_lookup(char *username);
User* hash_delete(char *str);
void init_ID_hash_table();
bool hash_ID_insert(Account *account);
Account* hash_ID_lookup(char *username);
Account* hash_ID_delete(char *str);
void print_table();
void print_ID_table();

#endif