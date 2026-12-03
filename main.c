#include <stdio.h>
#include <string.h>

#include "src/config.h"

#include "src/promotion/promotion.h"
#include "src/promotion/operations.h"

#include "src/storage/storage.h"
#include "src/storage/operations.h"

int main(){

    Storage* storage = createStorage();
    Promotion promotion = {0};

    char command[128];
    while(scanf("%s", command) == 1){

        if (strcmp(command, "QUIT") == 0){
            printf("BYE\n");
            destroyStorage(storage);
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
            int cnt, pro;
            scanf("%15s %d %15s %d", pid_A, &cnt, pid_B, &pro);
            promo(&promotion, pid_A, pid_B, cnt, pro);
        }

    // ============================ [DEBUGER] ============================
        #if DEBUG_FLAG == 1
        if (strcmp(command, "[help]") == 0){
            printf("  IMPORT <file_path>\n");
            printf("  PRICE  <pid> <price>\n");
            printf("  QUERY  <pid>\n");
            printf("  PROMO  <pid_A> <count> <pid_B> <discount>\n");
            printf("  QUIT\n");
            printf("--------------- [DEBUGER] ---------------\n");
            printf("  [Kill]    <pid>   <count>\n");
            printf("  [IsPromo] <pid_A> <count>\n");
            printf("  [help]\n\n");
        }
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
        #endif
    }

    destroyStorage(storage);
    return 0;
}