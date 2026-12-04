#ifndef PROMOTION_OPERATION_H
#define PROMOTION_OPERATION_H

#include "../config.h"
#include "../storage/storage.h"
#include "promotion.h"

/* Set a promotion: buy cnt units of pid_A to get pro% off pid_B. */
void promo(Promotion* promotion, char* pid_A, char* pid_B, int cnt, int pro);

#if DEBUG_FLAG == 1
/* 
 * Check promotion eligibility. 
 * Return 1 if eligible, or 0 otherwise.
 */
int isPromo(Storage* storage, Promotion* promotion, char* pid_A, int num);
#endif

#endif