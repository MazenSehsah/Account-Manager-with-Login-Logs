# Account Manager with Login Logs

## Introduction

This project is a **Account Manager** built in C using SQLite. It was
created as a final project for the CS50 course. The application allows
users to securely store, retrieve, and manage their accounts and
passwords in a local database. Additionally, it introduces
timestamps for when each account was created, ensuring better traceability and accountability.

The purpose of this project is to demonstrate knowledge of 
**C programming**, **SQL database management**, **memory handling**, and
secure coding practices while also showcasing practical application
development. By combining password storage with detailed logs of user
activity, the project illustrates how real-world applications manage
sensitive information responsibly.

## Features

-   **Add New Accounts**: Store account names, usernames, and encrypted
    passwords in the database.
-   **Retrieve Accounts**: List all accounts stored, including
    timestamps of account creation.
-   **Delete Accounts**: Remove accounts from the system when no longer
    needed.
-   **Logs Table**: Records all login and logout activities with
    timestamps for better auditing.
-   **Secure Password Handling**: Passwords are encrypted using caesar cipher(ROT13)
    before being stored in the database.
-   **Timestamps**: Each account has a `created_at` field marking the
    exact time it was added.

## Files in the Project

1.  **main.c**
    -   Contains the core C logic for interacting with the SQLite
        database.\
    -   Functions implemented include:
        -   `add_account`: Add a new account with timestamp and
            encrypted password.\
        -   `view_accounts`: Retrieve all accounts including
            `created_at`.\
        -   `delete_account`: Remove an account from the system.\
        -   `log_event`: Inserts login and logout events into the `logs`
            table.\
    -   Handles user input, database connections, prepared statements,
        and error checking.
2.  **password_manager.db**
    -   SQLite database file where account and log information is
        stored.\
    -   Contains two tables:
        -   `accounts` (id, account_name, username, password,
            created_at).\
        -   `logs` (id, action, timestamp).
3.  **README.md**
    -   Documentation file (this file). Explains how the project works,
        its design decisions, and how to use it.

## Database Schema

``` sql
CREATE TABLE accounts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    account_name TEXT NOT NULL,
    username TEXT NOT NULL,
    password TEXT NOT NULL,
    created_at TEXT DEFAULT (datetime('now'))
);

CREATE TABLE logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    action TEXT NOT NULL,
    timestamp TEXT DEFAULT (datetime('now'))
);
```

## Design Choices

While developing this project, several important design choices were
made:

1.  **Use of SQLite**
    -   SQLite was chosen because it is lightweight, serverless, and
        integrates easily with C programs.\
    -   It allows simple management of local data without requiring an
        external DBMS.
2.  **Password Encryption**
    -   Plaintext password storage is insecure. To add a basic layer of protection,
        this project uses a Caesar cipher (ROT13) to obfuscate passwords before
        saving them to the database. 
    -   This decision reflects real-world security practices.
3.  **Logs Table**
    -   The addition of a `logs` table was inspired by the need to audit
        user activity.\
    -   Every login or logout action is tracked with exact timestamps,
        improving transparency.
4.  **Account Timestamps**
    -   Each account has a `created_at` field to record the creation
        date and time.\
    -   This allows users and administrators to monitor when accounts
        were added.
5.  **Error Handling**
    -   All SQL operations are wrapped in error checks to provide
        meaningful messages in case of failures.\
    -   This ensures robustness and user-friendly feedback.

## How to Use

1.  **Compile the Program**

    ``` bash
    gcc main.c -o password_manager -lsqlite3
    ```

2.  **Run the Program**

    ``` bash
    ./password_manager
    ```

3.  **Menu Options**

    -   `1`: Add a new account.\
    -   `2`: View all accounts.\
    -   `3`: Delete an account.\
    -   `4`: Account search .\
    -   `5`: View all logs .\
    -   `6`: Exit the program.

4.  **Logs**

    -   Every login or logout is automatically stored in the `logs`
        table.\

    -   You can query logs directly in SQLite:

        ``` sql
        SELECT * FROM logs;
        ```

## Future Improvements

-   Add **password generator** functionality for stronger credentials.\
-   Encrypt the entire database file for extra protection.\
-   Provide a **graphical user interface (GUI)** using GTK or another
    framework.\
-   Add **multi-user support** so different users can have isolated sets
    of accounts.

## Author

This project was developed by **Mazen Sehsah** as part of the 
**CS50 Final Project**.\
It demonstrates the integration of **C programming**, **SQL databases**,
and **secure design principles** in a practical real-world application.