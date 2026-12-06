#include <stdio.h>
#include <string.h>

#include "promotion.h"
#include "operations.h"

void promo(Promotion* promotion, char pid_A[16], char pid_B[16], int cnt, int pct){

    strcpy(promotion->pid_A, pid_A);
    strcpy(promotion->pid_B, pid_B);
    promotion->count    = cnt;
    promotion->discount = pct;

    printf("OK PROMO\n");
};