#ifndef STORAGE_OPERATION_H
#define STORAGE_OPERATION_H

#include "../config.h"
#include "storage.h"

/* 
 * Parse a stock line into pid, name, qty, and cost. 
 * Return 0 on success, or 1 if invalid.
 */
int parseStockLine(const char* line, char* pid, char* name, int* qty, int* cost);

/* Import stock batches from file_path and report the result. */
void import(Storage* storage, char* file_path);

/* Set pid's price and report the result. */
void price(Storage* storage, char* pid, int price);

/* Print pid's product details and available batches. */
void query(Storage* storage, char* pid);

#if DEBUG_FLAG == 1
/* Deduct count units from pid and print debug output. */
void kill(Storage* storage, char* pid, int count);
#endif

#endif