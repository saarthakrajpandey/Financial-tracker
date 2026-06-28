#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transaction.h"

transaction *createTransaction(char type[], char description[], double amount, char status[]) {
    // Allocate memory for a new transaction node.
    transaction *newNode = malloc(sizeof(transaction));

    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }

    // Copy the transaction data into the new node.
    strcpy(newNode->type, type);
    strcpy(newNode->description, description);
    newNode->amount = amount;
    strcpy(newNode->status, status);
    newNode->next_pointer = NULL;

    return newNode;
}

transaction *addTransactionEnd(transaction *head, transaction *newNode) {

    // If the list is empty, the new node becomes the head.
    if (newNode == NULL) {
        return head;
    }

    if (head == NULL) {
        return newNode;
    }

    transaction *current = head;

    // Move through the list until the last transaction is reached.
    while (current->next_pointer != NULL) {
        current = current->next_pointer;
    }

    current->next_pointer = newNode;

    return head;
}

// Insert the new transaction at the requested position in the linked list.
transaction *insertTransactionAtPosition(transaction *head, transaction *newNode, int position) {
    if (newNode == NULL) {
        return head;
    }

    if (position <= 1 || head == NULL) {
        newNode->next_pointer = head;
        return newNode;
    }

    transaction *current = head;
    int currentPosition = 1;

    while (current->next_pointer != NULL && currentPosition < position - 1) {
        current = current->next_pointer;
        currentPosition++;
    }

    newNode->next_pointer = current->next_pointer;
    current->next_pointer = newNode;

    return head;
}

int deleteTransactionAtPosition(transaction *head, int position) {
    if (head == NULL) {
        return 0;
    }

    if (position <= 0) {
        return 0;
    }

    transaction *current = head;
    int currentPosition = 1;

    while (current != NULL && currentPosition < position) {
        current = current->next_pointer;
        currentPosition++;
    }

    if (current == NULL) {
        return 0;
    }

    // Mark the selected transaction as deleted instead of removing it immediately.
    strcpy(current->status, "--- d");
    return 1;
}

double calculateBalance(transaction *head) {
    double balance = 0.0;
    transaction *current = head;

    while (current != NULL) {
        // Add only non-deleted transactions when calculating the current balance.
        if (strcmp(current->status, "--- d") != 0) {
            balance += current->amount;
        }

        current = current->next_pointer;
    }

    return balance;
}

// Print the current balance and whether the user is within budget or over budget.
void printBudgetStatus(transaction *head) {
    double balance = calculateBalance(head);

    if (balance < 0) {
        printf("\nCurrent Balance: -$%.2f\n", -balance);
        printf("Budget Status: Over Budget!\n");
    } else {
        printf("\nCurrent Balance: $%.2f\n", balance);
        printf("Budget Status: Within Budget\n");
    }
}

// Display all transactions in the linked list with their position, amount, and status.
void printTransactions(transaction *head) {
    transaction *current = head;
    int position = 1;

    printf("\n[ Transactions ]\n");

    if (current == NULL) {
        printf("No transactions found.\n");
        return;
    }

    while (current != NULL) {
        if (current->amount >= 0) {
            printf("%d. %s +%.2f %s\n",
                position,
                current->description,
                current->amount,
                current->status);
        } else {
            printf("%d. %s %.2f %s\n",
                position,
                current->description,
                current->amount,
                current->status);
        }

        current = current->next_pointer;
        position++;
    }
}

// Print a summary of transactions that were inserted or marked for deletion before quitting.
void printUpdateSummary(transaction *head) {
    transaction *current = head;
    int position = 1;

    printf("\nUpdated Transaction Log (logs/transaction_log.txt) After Quitting\n\n");

    while (current != NULL) {
        if (strcmp(current->status, "--- d") == 0) {
            printf("- %s (%.2f) was removed\n",
                   current->description,
                   current->amount);
        }

        if (strcmp(current->status, "+++ i") == 0) {
            printf("- %s (%.2f) was inserted at position %d\n",
                   current->description,
                   current->amount,
                   position);
        }

        current = current->next_pointer;
        position++;
    }
}