#ifndef TRANSACTION_H
#define TRANSACTION_H

// Structure for one transaction node in the linked list.
typedef struct transaction {
    char type[4];
    char description[100];
    double amount;
    char status[10];
    struct transaction *next_pointer;
} transaction;

// Creates a new transaction node.
transaction *createTransaction(char type[], char description[], double amount, char status[]);

// Adds a transaction to the end of the linked list.
transaction *addTransactionEnd(transaction *head, transaction *newNode);

// Inserts a transaction at a specific position.
transaction *insertTransactionAtPosition(transaction *head, transaction *newNode, int position);

// Marks a transaction as deleted.
int deleteTransactionAtPosition(transaction *head, int position);

// Displays transactions and budget information.
void printTransactions(transaction *head);
double calculateBalance(transaction *head);
void printBudgetStatus(transaction *head);
void printUpdateSummary(transaction *head);

#endif