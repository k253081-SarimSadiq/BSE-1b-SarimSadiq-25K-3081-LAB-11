#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Transaction {
    char type[20];
    char date[20];
    float amount;
};

struct Account {
    char name[50];
    int accNo;
    char type[20];
    float balance;
    float interestRate;
    float minBalance;
    char createdDate[20];
    char lastTransactionDate[20];
    struct Transaction history[50];
    int tCount;
};

int main() {
    struct Account a;
    int choice;
    float amount;

    printf("Enter Name: ");
    scanf(" %[^\n]s", a.name);

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Type (Savings/Current/Fixed): ");
    scanf("%s", a.type);

    if (strcmp(a.type, "Savings") == 0) {
        a.minBalance = 1000;
        a.interestRate = 4;
    }
    else if (strcmp(a.type, "Current") == 0) {
        a.minBalance = 5000;
        a.interestRate = 0;
    }
    else {
        a.minBalance = 10000;
        a.interestRate = 7;
    }

    printf("Enter Account Creation Date: ");
    scanf("%s", a.createdDate);

    a.balance = a.minBalance;
    a.tCount = 0;

    do {
        printf("\n--- MENU ---\n");
        printf("1. Deposit\n2. Withdraw\n3. Show Details\n4. Show Transaction History\n5. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Amount to deposit: ");
            scanf("%f", &amount);

            a.balance += amount;

            strcpy(a.history[a.tCount].type, "Deposit");
            a.history[a.tCount].amount = amount;

            printf("Enter transaction date: ");
            scanf("%s", a.history[a.tCount].date);

            strcpy(a.lastTransactionDate, a.history[a.tCount].date);

            a.tCount++;
        }

        else if (choice == 2) {
            printf("Amount to withdraw: ");
            scanf("%f", &amount);

            if (a.balance - amount >= a.minBalance) {
                a.balance -= amount;

                strcpy(a.history[a.tCount].type, "Withdrawal");
                a.history[a.tCount].amount = amount;

                printf("Enter transaction date: ");
                scanf("%s", a.history[a.tCount].date);

                strcpy(a.lastTransactionDate, a.history[a.tCount].date);

                a.tCount++;
            } else {
                printf("Cannot withdraw. Minimum balance required!\n");
            }
        }

        else if (choice == 3) {
            printf("\nName: %s\nAccount #: %d\nType: %s\nBalance: %.2f\nInterest: %.2f%%\nCreated: %s\nLast Transaction: %s\n",
                   a.name, a.accNo, a.type, a.balance, a.interestRate, a.createdDate, a.lastTransactionDate);
        }

        else if (choice == 4) {
            int i;
            for (i = 0; i < a.tCount; i++) {
                printf("%s of %.2f on %s\n", a.history[i].type, a.history[i].amount, a.history[i].date);
            }
        }

    } while (choice != 5);

    return 0;
}

