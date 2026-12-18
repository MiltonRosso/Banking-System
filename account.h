#ifndef ACCOUNT_H
#define ACCOUNT_H

// Set size of account and routing numbers for this bank.
#define ID_LENGTH 12
#define ACCOUNT_NUM 11
#define ROUTING_NUM "000012344"

typedef struct User User;
typedef struct Account Account;

struct Account {

    // Account details
    char account_number[ACCOUNT_NUM + 1];
    char routing_num[10];
    int balance;
    char user_ID[ID_LENGTH + 1];
    char account_type;

    // Fees
    int overdraft_fee;
    int ATM_fee;
    int monthly_maintenance_fee;

    // Interest
    int interest_this_month;
    int rate;

    // Points to next account belonging to the same user.
    Account *next_account;
};

// Forward declared frunctions.
void print_money(int balance);
void print_rate(int rate);
void withdraw(Account *account, int withdraw_request);
void deposit(Account *account, int deposit_amount);
Account* add_account(Account *account);
Account* read_account_file(char *account_info, int *num_accounts);
bool write_account_file(char *filename, Account *accounts, int num_accounts);

#endif