#include <stdio.h>
#include <string.h>
#include <stdio.h>

#include "src/promotion/promotion.h"
#include "src/promotion/operations.h"

#include "src/storage/storage.h"
#include "src/storage/operations.h"

#include "src/carts/carts.h"
#include "src/carts/operations.h"

#include "src/finance/finance.h"
#include "src/finance/operations.h"

#include "src/SL/operations.h"

void checkout(Storage* storage, CartList* cartlist, 
              Promotion* promotion, Finance* finance, char cid[16]);

#define ADDITIONAL_FLAG 1

int main(){

    Storage*  storage   = createStorage();
    CartList* cartlist  = createCartList();
    Promotion promotion = {0};
    Finance   finance   = {0};

    char command[128];
    while(scanf("%s", command) == 1){

        if (strcmp(command, "QUIT") == 0){
            printf("BYE\n");
            destroyStorage(storage);
            destroyCartList(cartlist);
            return 0;
        }

        if (strcmp(command, "IMPORT") == 0){
            char path[128];
            scanf("%127s", path);
            import(storage, path);
        }
        if (strcmp(command, "PRICE") == 0){
            int p;
            char pid[16];
            scanf("%15s %d", pid, &p);
            price(storage, pid, p);
        }
        if (strcmp(command, "QUERY") == 0){
            char pid[16];
            scanf("%15s", pid);
            query(storage, pid);
        }
        if (strcmp(command, "PROMO") == 0){
            char pid_A[16];
            char pid_B[16];
            int cnt, pct;
            scanf("%15s %d %15s %d", pid_A, &cnt, pid_B, &pct);
            promo(&promotion, pid_A, pid_B, cnt, pct);
        }
        if (strcmp(command, "CART") == 0){
            char cid[16];
            scanf("%15s", cid);
            carts(cartlist, cid);
        }
        if (strcmp(command, "ADD") == 0){
            char cid[16];
            char pid[16];
            int qty;
            scanf("%15s %15s %d", cid, pid, &qty);
            add(storage, cartlist, cid, pid, qty);
        }
        if (strcmp(command, "REPORT") == 0){
            report(storage, &finance);
        }
        if (strcmp(command, "CHECKOUT") == 0){
            char cid[16];
            scanf("%15s", cid);
            checkout(storage, cartlist, &promotion, &finance, cid);
        }
        if (strcmp(command, "SAVE") == 0){
            char path[128];
            scanf("%127s", path);
            save(path, storage, &promotion, &finance);
        }
        if (strcmp(command, "LOAD") == 0){
            char path[128];
            scanf("%127s", path);
            load(path, &storage, &cartlist, &promotion, &finance);
        }

    // =========================== [ADDITIONAL] ==========================
        #if ADDITIONAL_FLAG == 1

        if (strcmp(command, "HELP") == 0){
            printf("  IMPORT   <file_path>\n");
            printf("  PRICE    <pid> <price>\n");
            printf("  AUTO     <pct>\n");
            printf("  QUERY    <pid>\n");
            printf("  PULL     <pid> <count>\n");
            printf("  PROMO    <pid_A> <count> <pid_B> <pct>\n");
            printf("  CART     <cid>\n");
            printf("  ADD      <cid> <pid> <qty>\n");
            printf("  REMOVE   <cid> <pid> <qty>\n");
            printf("  REVIEW   <cid>\n");
            printf("  CHECKOUT <cid>\n");
            printf("  QUIT\n");
            printf("  HELP\n");
            printf("\n");
        }
        if(strcmp(command, "AUTO") == 0){
            int pct;
            scanf("%d", &pct);
            auto_price(storage, pct);
        }
        if(strcmp(command, "REMOVE") == 0){
            char cid[16];
            char pid[16];
            int qty;
            scanf("%15s %15s %d", cid, pid, &qty);
            remove_cartitem(storage, cartlist, cid, pid, qty);
        }
        if (strcmp(command, "REVIEW") == 0){
            char cid[16];
            scanf("%15s", cid);
            review(cartlist, cid);
        }
        if (strcmp(command, "PULL") == 0){
            int num;
            char pid[16];
            scanf("%15s%d", pid, &num);
            pull(storage, pid, num);
        }

        #endif
    }

    destroyStorage(storage);
    destroyCartList(cartlist);
    return 0;
}