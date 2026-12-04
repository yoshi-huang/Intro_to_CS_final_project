#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../config.h"
#include "storage.h"
#include "operations.h"

int parseStockLine(const char* line, char* pid, char* name, int* qty, int* cost){

    const char *p1 = strstr(line, "###");
    if (!p1) return 1;
    const char *p2 = strstr(p1 + 3, "@@@");
    if (!p2) return 1;
    const char *p3 = strstr(p2 + 3, "&&&");
    if (!p3) return 1;

    size_t pid_len = p1 - line;
    const char *name_start = p1 + 3;
    size_t name_len = p2 - name_start;
    const char *qty_start = p2 + 3;
    size_t qty_len = p3 - qty_start;
    const char *cost_start = p3 + 3;

    memcpy(pid, line, pid_len);
    pid[pid_len] = '\0';

    memcpy(name, name_start, name_len);
    name[name_len] = '\0';

    char qty_buf[32] = {0};
    if (qty_len >= sizeof(qty_buf)) return 1;
    memcpy(qty_buf, qty_start, qty_len);
    
    *qty = atoi(qty_buf);
    *cost = atoi(cost_start);

    return 0;
};

void import(Storage* storage, char* file_path){
    
    FILE* fp = fopen(file_path, "r");
    if(fp == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    } 

    int count = 0;
    char tmp, buffer[128];
    while(fgets(buffer, sizeof(buffer), fp) != NULL){

        char pid[16];
        char name[32]; 
        int qty, cost;

        if (parseStockLine(buffer, pid, name, &qty, &cost) != 0) {
            printf("ERR INVALID\n");
            fclose(fp);
            return;
        }
        
        #if DEBUG_FLAG == 1
        printf("[DEBUG] parseStockLine: %8s %20s %3d %3d\n", pid, name, qty, cost);
        #endif

        Product* product = findProduct(storage, pid);
        if(product == NULL){
            int EXIT_CODE = createProduct(storage, pid, name);
            if (EXIT_CODE == 1){
                printf("ERR NO_PRODUCT\n");
                fclose(fp);
                return;
            }
        }

        int EXIT_CODE = addBatch(storage, pid, qty, cost);
        if (EXIT_CODE == 1){
            printf("ERR NO_PRODUCT\n");
            fclose(fp);
            return;
        }else
            count += 1;
    }

    fclose(fp);
    printf("OK IMPORT %d\n", count);
    return;
};

void price(Storage* storage, char* pid, int price){

    Product* product = findProduct(storage, pid);
    if(product == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    product->price = price;
    printf("OK PRICE %s %d\n", product->pid, product->price);
};

void query(Storage* storage, char* pid){
    
    Product* product = findProduct(storage, pid);
    if(product == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    Batch* batch = product->front;

    int stock = 0;
    while(batch != NULL){
        stock += batch->qty;
        batch = batch->next;
    }

    /*  
     * QUERY <pid> <name> price=<price> stock=<stock>
     *   #<batch_id> qty=<qty> cost=<unit_cost>
     */ 
    printf("QUERY %s %s ", product->pid, product->name);
    if (product->price == -1)
        printf("price=none stock=%d\n", stock);
    else
        printf("price=%d stock=%d\n", product->price, stock);

    batch = product->front;
    while(batch != NULL){
        printf("  #%d qty=%d cost=%d\n", batch->bid, batch->qty, batch->cost);
        batch = batch->next;
    }

};


void auto_price(Storage* storage, int pct){
    
    Product* product = storage->head;
    printf("OK AUTO %d%%\n", 100+pct);
   
    while(product != NULL){
        
        if (product->front != NULL){
            product->price = ((100+pct)*product->front->cost)/100;
            printf("  PRICE %s %d\n", product->pid, product->price);
        }else
            printf("  PRICE %s OUT OF STOCK\n", product->pid);

        product = product->next;
    }
}

#if DEBUG_FLAG == 1
void kill(Storage* storage, char* pid, int count){
    
    Product* product = findProduct(storage, pid);
    if(product == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    printf("[DEBUG] [Kill] %s %d\n", pid, count);
    for(int i=0; i<count; i++){

        Item* item = popStock(storage, pid);
        if (item == NULL){
            printf("--- --- --- --- Out of stock --- --- --- ---\n");
            query(storage, pid);
            printf("--- --- --- --- --- ---- --- --- --- --- ---\n");
            return;
        }

        printf("  #%d price =%3d cost =%3d\n", item->bid, item->price, item->cost);

        if(product->front != NULL)
            printf("     batch left = %d\n", product->front->qty);
        else
            printf("     batch left = 0\n");

        free(item);
    }
};
#endif