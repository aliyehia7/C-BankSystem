#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <string.h>

#define MAX_NAME 100
#define MAX_PASS 20

typedef struct
{
    char fullname[MAX_NAME];
    char username[11];
    char password[MAX_PASS];
} user;

void createPassword(char *dest)
{
    char pass1[MAX_PASS];
    char pass2[MAX_PASS];

    while (1)
    {
        printf("Create a password (min 8 chars, 1 uppercase, 1 lowercase, 1 number)\nEnter password: ");
        fgets(pass1, sizeof(pass1), stdin);
        pass1[strcspn(pass1, "\n")] = '\0';

        int len = strlen(pass1);
        int hasUpper = 0, hasLower = 0, hasDigit = 0;

        for (int i = 0; i < len; i++)
        {
            if (isupper(pass1[i]))
                hasUpper = 1;
            if (islower(pass1[i]))
                hasLower = 1;
            if (isdigit(pass1[i]))
                hasDigit = 1;
        }

        if (len >= 8 && hasUpper && hasLower && hasDigit)
        {
            printf("Confirm your password: ");
            fgets(pass2, sizeof(pass2), stdin);
            pass2[strcspn(pass2, "\n")] = '\0';

            if (strcmp(pass1, pass2) == 0)
            {
                strncpy(dest, pass1, MAX_PASS);
                printf("Password set successfully.\n\n");
                return;
            }
            else
            {
                printf("Error: Passwords do not match, Restarting process.\n\n");
            }
        }
        else
        {
            printf("Error: Password is too weak, Try again.\n\n");
        }
    }
}

bool userExists()
{
    FILE *fp = fopen("users.dat", "rb");
    if (fp == NULL)
        return false;
    fclose(fp);
    return true;
}

void registerUser(user *u)
{
    if (userExists())
    {
        printf("A user is already registered. Delete the existing account first if you want to create a new one.\n");
        return;
    }

    printf("\n--- Sign Up ---\n");

    printf("\nEnter full name: ");
    scanf(" %[^\n]", u->fullname);

    printf("Enter username: ");
    scanf(" %s", u->username);

    while (getchar() != '\n')
        ;

    createPassword(u->password);

    // Save to file
    FILE *fp = fopen("users.dat", "wb");
    if (fp == NULL)
    {
        printf("Error saving user data.\n");
        return;
    }
    fwrite(u, sizeof(user), 1, fp);
    fclose(fp);

    printf("User saved successfully!\n");
}

bool loginUser(user *u)
{
    char username[11];
    char password[MAX_PASS];

    // Load saved user from file first
    FILE *fp = fopen("users.dat", "rb");
    if (fp == NULL)
    {
        printf("No registered user found. Please sign up first.\n");
        return false;
    }
    fread(u, sizeof(user), 1, fp);
    fclose(fp);

    printf("\n--- Log In ---");
    printf("\nEnter Username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    if (strcmp(u->username, username) == 0 && strcmp(u->password, password) == 0)
    {
        printf("\nWelcome, %s\n", u->fullname);
        return true;
    }

    printf("Incorrect username or password.\n");
    return false;
}

void deleteUser()
{
    user u;
    FILE *fp = fopen("users.dat", "rb");
    if (fp == NULL)
    {
        printf("No user account found to delete.\n");
        return;
    }
    fread(&u, sizeof(user), 1, fp);
    fclose(fp);

    char pass[MAX_PASS];
    while (1)
    {
        printf("Confirm your password: ");
        fgets(pass, sizeof(pass), stdin);
        pass[strcspn(pass, "\n")] = '\0';

        if (strcmp(pass, u.password) == 0)
        {
            printf("Password confirmed.\n");
            if (remove("users.dat") == 0)
                printf("User account deleted successfully.\n");
            else
                printf("Error deleting account.\n");
            return;
        }
        else
        {
            printf("Password incorrect. Please try again.\n");
        }
    }
}

int main()
{
    user activeUser;
    int choice;
    bool isLoggedIn = false;

    printf("=== BANKING DATABASE SYSTEM TEST ===\n");
    printf("Note: Data is saved to 'users.dat'. Try registering a user,\n");
    printf("closing the program, and logging in on the next run.\n");

    while (1)
    {
        if (!isLoggedIn)
        {
            printf("\n--- Main Menu ---\n");
            printf("1. Sign Up\n");
            printf("2. Log In\n");
            printf("3. Delete account\n");
            printf("4. Exit Program\n\n");
            printf("Enter choice: ");

            if (scanf("%d", &choice) != 1)
            {
                printf("Invalid input type. Exiting.\n");
                break;
            }
            while (getchar() != '\n')
                ;

            if (choice == 1)
            {
                registerUser(&activeUser);
            }
            else if (choice == 2)
            {
                if (loginUser(&activeUser))
                {
                    isLoggedIn = true;
                }
            }
            else if (choice == 3)
            {
                deleteUser();
            }
            else if (choice == 4)
            {
                printf("Exiting test environment. Goodbye!\n");
                break;
            }
            else
            {
                printf("Invalid selection. Try again.\n");
            }
        }
        else
        {
            printf("\n[User Session: Active]\n");
            printf("Logged in as: %s (Username: %s)\n", activeUser.fullname, activeUser.username);
            printf("1. Log Out\n");
            printf("2. Exit Program\n");
            printf("Enter choice: ");

            if (scanf("%d", &choice) != 1)
                break;
            while (getchar() != '\n')
                ;

            if (choice == 1)
            {
                isLoggedIn = false;
                printf("Logged out successfully.\n");
            }
            else if (choice == 2)
            {
                printf("Exiting program. Goodbye!\n");
                break;
            }
            else
            {
                printf("Invalid selection.\n");
            }
        }
    }

    return 0;
}