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
    Account *next_user_account;

    // Points to the next account in the hash tables collision chain.
    Account *next_hash_account;
};

// Forward declared frunctions.
void print_balance(int balance);
void print_rate(int rate);
void withdraw(Account *account, int withdraw_request);
void deposit(Account *account, int deposit_amount);
void ATM_fee(Account *accounnt, int fee);
void overdraft_fee(Account *account, int fee);
void monthly_maintenance_fee(Account *account, int fee);
void compound_interest(Account *account, int compound_frequency);
Account* add_account(Account *account);
Account* read_account_file(char *account_info, int *num_accounts);
Account* open_checking_account(int init_deposit, User* user);
Account* open_savings_account(int init_deposit, User* user);

#endif