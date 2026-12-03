#include <stdio.h>
#include <string.h>

#include "src/config.h"
#include "src/storage/storage.h"
#include "src/storage/operations.h"

int main(){

    Storage* storage = createStorage();

    char command[128];
    while(scanf("%s", command) == 1){

        if (strcmp(command, "QUIT") == 0) return 0;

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
        if (strcmp(command, "[Kill]") == 0){
            int num;
            char pid[16];
            scanf("%15s%d", pid, &num);
            kill(storage, pid, num);
        }
    }

    return 0;
}