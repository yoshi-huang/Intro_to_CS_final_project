#ifndef PROMOTION_OPERATION_H
#define PROMOTION_OPERATION_H

#include "../storage/storage.h"
#include "promotion.h"

/* Set a promotion: buy cnt units of pid_A to get pro% off pid_B. */
void promo(Promotion* promotion, char pid_A[16], char pid_B[16], int cnt, int pro);

/* 
 * Check promotion eligibility. 
 * Return 1 if eligible, or 0 otherwise.
 */
int isPromo(Storage* storage, Promotion* promotion, char* pid_A, int num);

#endif