#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <sqlite3.h>

void caesar_cipher(char *text)
{
    for (int i = 0; i < strlen(text); i++)
    {
        if (isupper(text[i]))
        {
            text[i] = ((text[i] - 'A' + 13) % 26) + 'A';
        }
        else if (islower(text[i]))
        {
            text[i] = ((text[i] - 'a' + 13) % 26) + 'a';
        }
    }
}
void log_action(sqlite3 *db, const char *action)
{
    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO logs (action) VALUES (?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, action, -1, SQLITE_TRANSIENT);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }
}
void show_logs(sqlite3 *db)
{
    sqlite3_stmt *stmt;
    const char *sql = "SELECT id, action, timestamp FROM logs ORDER BY id DESC;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK)
    {
        printf("\n--- Logs ---\n");
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            int id = sqlite3_column_int(stmt, 0);
            const char *action = (const char *)sqlite3_column_text(stmt, 1);
            const char *timestamp = (const char *)sqlite3_column_text(stmt, 2);
            printf("[%d] %s at %s\n", id, action, timestamp);
        }
        sqlite3_finalize(stmt);
    }
}

void add_account(sqlite3 *db)
{
    const char *sql = "INSERT INTO accounts (service, username, password) VALUES (?, ?, ?);";
    sqlite3_stmt *stmt;
    char service[50];
    char password[50];
    char username[50];

    printf ("Service: ");
    fgets(service, sizeof(service), stdin);
    service[strcspn(service, "\n")] = 0;

    printf ("Username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf ("Password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    caesar_cipher(password);

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }

    sqlite3_bind_text(stmt, 1, service, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, username, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, password, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) != SQLITE_DONE)
        fprintf(stderr, "Error inserting data: %s\n", sqlite3_errmsg(db));
    else
        printf("Account added successfully!\n");

    sqlite3_finalize(stmt);
}
void show_all_accounts(sqlite3 *db)
{
    
    const char *sql = "SELECT id, service, username, created_at FROM accounts";
    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }
    printf("\nAll accounts:\n");
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        printf("ID : %d | Service : %s | Username : %s | Created_at : %s\n",
                            sqlite3_column_int(stmt, 0),
                            sqlite3_column_text(stmt, 1),
                            sqlite3_column_text(stmt, 2),
                            sqlite3_column_text(stmt, 3));

    }
    sqlite3_finalize(stmt);
}
void Search(sqlite3 *db)
{
    char username[50];
    printf("Enter the username you want to search for: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;
    char *sql = "SELECT id, service, username FROM accounts WHERE username LIKE ?";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(db));
        return;
    }
    char search_pattern[60];
    snprintf(search_pattern, sizeof(search_pattern), "%%%s%%", username);
    sqlite3_bind_text(stmt, 1, search_pattern, -1, SQLITE_STATIC);

    printf("\nSearch results:\n");
    int found = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        found = 1;
        printf("ID: %d | Service: %s | Username: %s \n",
               sqlite3_column_int(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2));
    }

    if (!found)
        printf("No matching accounts found.\n");

    sqlite3_finalize(stmt);

}
void Delete(sqlite3 *db)
{
    printf("\nAll Accounts : \n");
    show_all_accounts(db);
    int id;
    printf("Enter the id that you want to delete it : ");
    scanf("%d", &id);
    while (getchar() != '\n'); 
    char password[50];
    printf("Enter the password : ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;
    caesar_cipher(password);
    const char *pass = "SELECT password FROM accounts WHERE id = ?";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, pass, -1, &stmt, NULL) != SQLITE_OK)
    {
        fprintf(stderr, "Failed to prepare SELECT statement: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        const unsigned char *db_password = sqlite3_column_text(stmt, 0);
        if (strcmp((const char*)db_password, password) == 0)
        {
            sqlite3_finalize(stmt); 

            const char *sql_delete = "DELETE FROM accounts WHERE id = ?";
            if (sqlite3_prepare_v2(db, sql_delete, -1, &stmt, NULL) != SQLITE_OK)
            {
                fprintf(stderr, "Failed to prepare DELETE statement: %s\n", sqlite3_errmsg(db));
                return;
            }
            sqlite3_bind_int(stmt, 1, id);

            if (sqlite3_step(stmt) != SQLITE_DONE)
                fprintf(stderr, "Error deleting account: %s\n", sqlite3_errmsg(db));
            else
                printf("Account deleted successfully!\n");

            sqlite3_finalize(stmt);
        }
        else
        {
            printf("Password incorrect. Account not deleted.\n");
            sqlite3_finalize(stmt);
        }
    }
    else
    {
        printf("No account found with that ID.\n");
        sqlite3_finalize(stmt);
    }
}

int main(void)
{
    sqlite3 *db;
    char *error_message = 0;

    int return_code = sqlite3_open("password_manager.db", &db);
    if (return_code != SQLITE_OK)
    {
        fprintf(stderr,"Can't open database: %s\n", sqlite3_errmsg(db));
        return 1;
    }
    printf("Database opened successfully!\n");


   // Creating Table if not exist
    char *sql = "CREATE TABLE IF NOT EXISTS accounts ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "service TEXT NOT NULL,"
                "username TEXT NOT NULL,"
                "password TEXT NOT NULL,"
                "created_at TEXT DEFAULT (datetime('now'))"
            ");";

    return_code = sqlite3_exec(db, sql, 0, 0, &error_message);
    
    const char *create_logs_table =
    "CREATE TABLE IF NOT EXISTS logs ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
    "action TEXT NOT NULL, "
    "timestamp TEXT DEFAULT (datetime('now'))"
    ");";
    int rc = sqlite3_exec(db, create_logs_table, 0, 0, &error_message);
    if (rc != SQLITE_OK) 
    {
        fprintf(stderr, "SQL error creating logs table: %s\n", error_message);
        sqlite3_free(error_message);
    }

    if (return_code != SQLITE_OK)
    {
        fprintf(stderr, "SQL error: %s\n", error_message);
        sqlite3_free(error_message);
        sqlite3_close(db);
        return 1;
    }
    printf("Table 'accounts' created successfully!\n");
    


    // add account
    int num;
do {
    printf("\nMenu:\n");
    printf("1. Add Account\n");
    printf("2. Search Account\n");
    printf("3. Delete Account\n");
    printf("4. Show All Accounts\n");
    printf("5. Show All Logs\n");
    printf("6. Exit\n");
    printf("Your Choice: ");
    scanf("%d", &num);
    while (getchar() != '\n'); // To clean buffer

    
    switch(num)
    {
        case 1:
            add_account(db);
            log_action(db, "New account added");
            break;
        case 2:
            Search(db);
            break;
        case 3:
            Delete(db);
            log_action(db, "Account deleted");
            break;
        case 4:
            show_all_accounts(db);
            break;
        case 5:
            show_logs(db);
            break;
        case 6:
            printf("Exiting...\n");
            break;
           
        default:
            printf("Invalid choice, try again.\n");
    }

} while(num != 6);

    sqlite3_close(db);
    return 0;
}