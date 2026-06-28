#ifndef FILE_READER_H
#define FILE_READER_H

#include "transaction.h"

// Loads transactions from the log file into a linked list.
transaction *loadTransactions();

// Saves the current linked list back into the log file.
void saveTransactions(transaction *head);

#endif