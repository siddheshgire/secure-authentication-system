#include <stdio.h>
#include <string.h>
#include <conio.h>

#define MAX_USERS 10
#define MAX_LEN 50

struct User {
    char username[MAX_LEN];
    char password[MAX_LEN];
};

struct User users[MAX_USERS];
int userCount = 0;

void getPassword(char *password) {
    char ch;
    int i = 0;

    while (1) {
        ch = getch();

        if (ch == 13) // Enter key
            break;

        if (ch == 8 && i > 0) { // Backspace
            i--;
            printf("\b \b");
        } else {
            password[i++] = ch;
            printf("*");
        }
    }

    password[i] = '\0';
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }

    printf("Enter username: ");
    scanf("%s", users[userCount].username);

    printf("Enter password: ");
    getPassword(users[userCount].password);

    userCount++;

    printf("\nUser registered successfully!\n");
}

void loginUser() {
    char username[MAX_LEN];
    char password[MAX_LEN];

    printf("Enter username: ");
    scanf("%s", username);

    printf("Enter password: ");
    getPassword(password);

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            printf("\nLogin successful! Welcome %s\n", username);
            return;
        }
    }

    printf("\nInvalid username or password\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Secure User Management System =====\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            registerUser();
            break;

        case 2:
            loginUser();
            break;

        case 3:
            return 0;

        default:
            printf("Invalid choice\n");
        }
    }
}