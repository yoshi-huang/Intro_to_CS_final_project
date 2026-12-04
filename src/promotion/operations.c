#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../config.h"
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

#if DEBUG_FLAG == 1
/*
 * if pid_A, pid_B, count, all valid, return 1, else 0
 */
int isPromo(Storage* storage, Promotion* promotion, char* pid_A, int num){

    printf("[DEBUG] [IsPromo] %s %d\n", pid_A, num);
    
    char pid_B[16];
    if(strcmp(promotion->pid_A, pid_A) == 0)
        strcpy(pid_B, promotion->pid_B);
    else{
        printf("  #NO PROMOTION (A): %s\n", pid_A);
        return 0;
    }

    Product* product = findProduct(storage, pid_B);
    if(product == NULL){
        printf("  #NO PRODUCT (B): %s\n", pid_B);
        return 0;
    }

    if (num >= promotion->count){
        printf("  #%s get %d%% off\n", pid_B, promotion->discount);
        return 1;
    }else{
        printf("  #Order quantity is too small\n");
        return 0;
    }
};
#endif