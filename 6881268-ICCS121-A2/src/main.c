#include <stdio.h>
#include <string.h>
#include "transaction.h"
#include "file_reader.h"

int main() {
    // Head pointer stores the first transaction in the linked list.
    transaction *head = NULL;
    char yes_no;
    char command[50];

    printf("-----------------------------------------------------\n");
    printf("Welcome to your Personal Finance Tracker!\n\n");

    // Ask user whether to load the previous transaction log from file.
    printf("Would you like to resume your previous session? (y/n): ");
    scanf(" %c", &yes_no);

    // If user chooses yes, load saved transactions into the linked list.
    if (yes_no == 'y' || yes_no == 'Y') {
        printf("\nResuming from last session...\n");
        head = loadTransactions(); //Calls the function
    } else {
        printf("Done. Exiting program.\n");
    }
    printf("-----------------------------------------------------\n");

    // Main command loop keeps running until the user enters "quit".
    while (1) {
        printf("\nEnter command: ");
        scanf(" %49[^\n]", command);

        // Print all current transactions with their status markers.
        if (strcmp(command, "print") == 0) {
            printTransactions(head);
            printf("-----------------------------------------------------\n");
        }

        // Save all non-deleted transactions to the log file before exiting.
        else if (strcmp(command, "quit") == 0) {
            printUpdateSummary(head);
            printf("Saving transactions to file...\n");
            saveTransactions(head);
            printf("Done. Exiting program.\n");
            printf("-----------------------------------------------------\n");
            break;
        }

        else if (strcmp(command, "add expense") == 0) {
            char description[100];
            double amount;
            int position;
        
            printf("Enter expense description: ");
            scanf(" %99[^\n]", description);
        
            printf("Enter amount: ");
            scanf("%lf", &amount);
        
            if (amount < 0) {
                printf("Amount cannot be negative.\n");
            } else {
                printf("Insert at position: ");
                scanf("%d", &position);
                printf("-----------------------------------------------------\n");
        
                // Convert expense amount to negative before storing it.
                amount = -amount;
        
                transaction *newNode = createTransaction("EXP", description, amount, "+++ i");
                head = insertTransactionAtPosition(head, newNode, position);
        
                printf("Expense added at position %d.\n", position);
                printBudgetStatus(head);
                printf("-----------------------------------------------------\n");
            }
        }
        // For adding income
        else if (strcmp(command, "add income") == 0) {
            char description[100];
            double amount;
            int position;
        
            printf("Enter income description: ");
            scanf(" %99[^\n]", description);
        
            printf("Enter amount: ");
            scanf("%lf", &amount);
        
            if (amount < 0) {
                printf("Amount cannot be negative.\n");
            } else {
                printf("Insert at position: ");
                scanf("%d", &position);
                printf("-----------------------------------------------------\n");
        
                transaction *newNode = createTransaction("INC", description, amount, "+++ i");
                head = insertTransactionAtPosition(head, newNode, position);
        
                printf("Income added at position %d.\n", position);
                printBudgetStatus(head);
                printf("-----------------------------------------------------\n");
            }
        }
        // For deleting an entry
        else if (strncmp(command, "delete ", 7) == 0) {
            int position;
        
            if (sscanf(command, "delete %d", &position) == 1) {
                int deleted = deleteTransactionAtPosition(head, position);
        
                if (deleted) {
                    printf("Transaction at position %d marked for deletion.\n", position);
                    printf("-----------------------------------------------------\n");
                } else {
                    printf("Invalid delete position.\n");
                    printf("-----------------------------------------------------\n");
                }
            } else {
                printf("Invalid delete command.\n");
                printf("-----------------------------------------------------\n");
            }
        }
        else {
            printf("Invalid command.\n");
            printf("-----------------------------------------------------\n");
        }
    }

    return 0;
}