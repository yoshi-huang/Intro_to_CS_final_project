#include <stdio.h>
#include <string.h>

#include "../promotion/promotion.h"
#include "../storage/storage.h"
#include "../carts/carts.h"
#include "../finance/finance.h"

#include "operations.h"

void save(char file_path[128], 
    Storage* storage, Promotion* promotion, Finance* finance){

    FILE* fp = fopen(file_path, "w");
    if (fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }

    fprintf(fp, "NEXT_BATCH %d\n", storage->next_batch_id);
    fprintf(fp, "PRODUCTS %d\n", storage->count);

    int batch_count = 0;
    Product* product = storage->head;

    while(product != NULL){

        Batch* batch = product->front;
        while(batch != NULL){
            batch_count += 1;
            batch = batch->next;
        }

        fprintf(fp, "%s %d\n", product->pid, product->price);
        fprintf(fp, "%s\n", product->name);
        product = product->next;
    }

    int ispromo = strcmp(promotion->pid_A, "\0");
    fprintf(fp, "PROMO %d\n", ispromo!=0);
    if(ispromo)
        fprintf(fp, "%s %d %s %d\n", promotion->pid_A, promotion->count, promotion->pid_B, promotion->discount);
    
    fprintf(fp, "TOTALS %d %d %d\n", finance->revenue, finance->cogs, finance->gift_cost);

    fprintf(fp, "BATCHES %d\n", batch_count);
    product = storage->head;
    while(product != NULL){

        Batch* batch = product->front;
        while(batch != NULL){
            batch_count += 1;
            
            fprintf(fp, "%s %d %d %d\n", product->pid, batch->bid, batch->qty, batch->cost);
            batch = batch->next;
        }
        product = product->next;
    }
    fclose(fp);
    printf("OK SAVE\n");
};

void load(char file_path[128], 
    Storage** storage, CartList** cartlist,
    Promotion* promotion, Finance* finance){

    FILE* fp = fopen(file_path, "r");
    if (fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }

    destroyStorage(*storage);
    destroyCartList(*cartlist);

    *storage   = createStorage();
    *cartlist  = createCartList();

    char title[32];
    int next_batch_id, count;

    fscanf(fp, "%s %d", title, &next_batch_id);
    fscanf(fp, "%s %d", title, &count);

    for(int i=0; i<count; i++){
        
        char pid[16];
        char name[32];
        int price;

        fscanf(fp, "%15s %d", pid, &price);
        fscanf(fp, "%c%[^\n]%c", title, name, title);
        
        createProduct(*storage, pid, name);
        Product* product = findProduct(*storage, pid);
        product->price =price;
    }

    int ispromo;
    fscanf(fp, "%s %d", title, &ispromo);
    if(ispromo){
        char pid_A[16];
        char pid_B[16];
        int count;
        int discount;
        fscanf(fp, "%15s %d %15s %d", pid_A, &count, pid_B, &discount);

        strcpy(promotion->pid_A, pid_A);
        strcpy(promotion->pid_B, pid_B);
        promotion->count = count;
        promotion->discount = discount;
    }else{
        promotion->pid_A[0] = '\0';
        promotion->pid_B[0] = '\0';
        promotion->count = 0;
        promotion->discount = 0;
    }

    int revenue = 0;
    int cogs = 0;
    int gift_cost = 0;
    fscanf(fp, "%s %d %d %d", title, &revenue, &cogs, &gift_cost);
    finance->revenue   = revenue;
    finance->cogs      = cogs;
    finance->gift_cost = gift_cost;

    int batch_count;
    fscanf(fp, "%s %d", title, &batch_count);
    for(int i=0; i<batch_count; i++){
        
        char pid[16];
        int bid, qty, cost;
        fscanf(fp, "%15s %d %d %d", pid, &bid, &qty, &cost);

        Batch* batch = addBatch(*storage, pid, qty, cost);
        batch->bid   = bid;
    }

    (*storage)->next_batch_id = next_batch_id;
    (*storage)->count = count;

    fclose(fp);
    printf("OK LOAD\n");
};