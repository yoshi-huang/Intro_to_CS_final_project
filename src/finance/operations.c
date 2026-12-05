#include <stdio.h>

#include "../storage/storage.h"
#include "finance.h"

void report(Storage* storage, Finance* finance){

    printf("REPORT\n");

    // query ALL stock:
    Product* product = storage->head;

    while(product != NULL){

        Batch* batch = product->front;

        int stock = 0;
        int cost  = 0;
        while(batch != NULL){
            stock += batch->qty;
            cost  += batch->qty * batch->cost;
            batch = batch->next;
        }
        if (stock > 0)
            printf("  %s stock=%d value=%d\n", product->pid, stock, cost);

        product = product->next;
    }

    // finence:
    printf("REVENUE %d\n",  finance->revenue);
    printf("COGS %d\n",     finance->cogs);
    printf("GIFTCOST %d\n", finance->gift_cost);

    printf("PROFIT %d\n", finance->revenue - finance->cogs - finance->gift_cost);
};