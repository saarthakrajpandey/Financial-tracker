#include <stdio.h>
#include <string.h>
#include "file_reader.h"
#include "transaction.h"

transaction *loadTransactions() {
    // Open the transaction log file in read mode.
    FILE *file = fopen("logs/transaction_log.txt", "r");

    // If the file does not exist, start with an empty linked list.
    if (file == NULL) {
        printf("No previous transaction log found. Starting new transaction list.\n");
        return NULL;
    }

    // Head pointer stores the first transaction loaded from the file.
    transaction *head = NULL;
    char line[256];

    // Read the file one line at a time until the end of the file.
    while (fgets(line, sizeof(line), file) != NULL) {

        // Skip comment lines and empty lines in the transaction log.
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        char type[4];
        char description[100];
        double amount;

        // Split each valid line into type, description, and amount.
        int result = sscanf(line, "%3[^|]|%99[^|]|%lf", type, description, &amount);

        if (result == 3) {
            // Create a saved transaction node and add it to the end of the linked list.
            transaction *newNode = createTransaction(type, description, amount, "(saved)");
            head = addTransactionEnd(head, newNode);
        }
    }

    fclose(file);

    printf("Previous transactions loaded.\n");
    return head;
}
    
void saveTransactions(transaction *head) {

    // Open the transaction log in write mode to overwrite it when quitting.
    FILE *file = fopen("logs/transaction_log.txt", "w");

    if (file == NULL) {
        printf("Could not open transaction log for writing.\n");
        return;
    }

    fprintf(file, "# Format: TYPE|DESCRIPTION|AMOUNT\n");
    fprintf(file, "# TYPE: INC (Income) or EXP (Expense)\n");
    fprintf(file, "# AMOUNT: Positive decimal number\n\n");

    transaction *current = head;

    while (current != NULL) {
        // Save only transactions that were not marked for deletion.
        if (strcmp(current->status, "--- d") != 0) {
            fprintf(file, "%s|%s|%.2f\n",
                    current->type,
                    current->description,
                    current->amount);
        }

        current = current->next_pointer;
    }

    fclose(file);
}