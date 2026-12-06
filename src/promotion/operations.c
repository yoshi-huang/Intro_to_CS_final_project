#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "../storage/storage.h"
#include "promotion.h"
#include "operations.h"

void promo(Promotion* promotion, char* pid_A, char* pid_B, int cnt, int pct){

    strcpy(promotion->pid_A, pid_A);
    strcpy(promotion->pid_B, pid_B);
    promotion->count    = cnt;
    promotion->discount = pct;

    printf("OK PROMO\n");
};