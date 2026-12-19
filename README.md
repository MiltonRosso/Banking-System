# Bank Account Manager

## Description
A command-line banking program written in C. It loads users and bank
accounts from two CSV files, lets a user log in with a username and
password, and then lets them view their user details, view all of their
accounts (balance, fees, interest, account/routing numbers), and make a
deposit. Deposits are saved back to the accounts CSV file.

## How to Build and Run
Compile with:

    make

Run with exactly two command-line arguments (users file, then accounts file):

    ./a.out users_10.csv accounts_10.csv

## How to Login
Username: <type jrivera>
Password: <type Rivera7>

Menu options:
`u` = user details,
`a` = view accounts,
`d` = make a deposit,
`l` = return to login,
`q` = quit.

Deposits are entered as dollars and cents, e.g. `0.50` or `1.50`.
Any other format will crash.

## Data Files
- `users_10.csv` - username, email, password, user ID
- `accounts_10.csv` - account number, routing number, balance (in cents),
  user ID, account type, fees, interest, rate
- `users_1000.csv` - larger version of users_10
- `accounts_2000.csv` - larger version of accounts_10

## Something Not Taught in Class
Hash tables. Usernames are stored in a hash table that uses linear
probing to resolve collisions. Accounts are stored in a second hash
table keyed by user ID, which uses separate chaining (linked lists) so
one user can have multiple accounts.

## Concepts Used
- malloc/realloc for dynamically growing arrays of structs
- Makefile
- Assigning through pointers (`*num_users = ...`, `str_trim`)
- Looping with pointer increment (`write_account_file`, `main`)
- Freeing all allocated memory
- Reading and writing CSV files