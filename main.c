#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "src/config.h"

#include "src/promotion/promotion.h"
#include "src/promotion/operations.h"

#include "src/storage/storage.h"
#include "src/storage/operations.h"

#include "src/carts/carts.h"
#include "src/carts/operations.h"



int main(){

    Storage* storage = createStorage();
    CartList* cartlist = createCartList();
    Promotion promotion = {0};

    char command[128];
    while(scanf("%s", command) == 1){

        if (strcmp(command, "QUIT") == 0){
            printf("BYE\n");
            destroyStorage(storage);
            destroyCartList(cartlist);
            return 0;
        }

        if (strcmp(command, "IMPORT") == 0){
            char path[48];
            scanf("%40s", path);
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

    // =========================== [ADDITIONAL] ==========================

        
        if (strcmp(command, "HELP") == 0){
            printf("  IMPORT <file_path>\n");
            printf("  PRICE  <pid> <price>\n");
            printf("  AUTO   <pct>\n");
            printf("  QUERY  <pid>\n");
            printf("  PROMO  <pid_A> <count> <pid_B> <pct>\n");
            printf("  CART   <cid>\n");
            printf("  ADD    <cid> <pid> <qty>\n");
            printf("  REMOVE <cid> <pid> <qty>\n");
            printf("  QUIT\n");
            printf("  HELP\n");
            printf("--------------- [DEBUGER] ---------------\n");
            printf("  [Kill]      <pid>   <count>\n");
            printf("  [IsPromo]   <pid_A> <count>\n");
            printf("  [CheckCart] <cid>\n");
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

    // ============================ [DEBUGER] ============================
        #if DEBUG_FLAG == 1
        if (strcmp(command, "[Kill]") == 0){
            int num;
            char pid[16];
            scanf("%15s%d", pid, &num);
            kill(storage, pid, num);
        }
        if (strcmp(command, "[IsPromo]") == 0){
            int num;
            char pid[16];
            scanf("%15s%d", pid, &num);
            isPromo(storage, &promotion, pid, num);
        }
        if (strcmp(command, "[CheckCart]") == 0){
            char cid[16];
            scanf("%15s", cid);
            checkCart(cartlist, cid);
        }
        #endif
    }

    destroyStorage(storage);
    destroyCartList(cartlist);
    return 0;
}