#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DEBUG_FLAG 1

#include "src/storage/storage.h"

int import(Storage* storage, char* file_path){
    
    FILE* fp = fopen(file_path, "r");
    if(fp == NULL) return 1;

    char tmp, buffer[128];
    while(fscanf(fp, "%[^\n]%c", buffer, tmp) == 2){

        char pid[16];
        char name[32]; 
        int qty, cost;
        parseStockLine(buffer, pid, name, &qty, &cost);

        int EXIT_CODE = addBatch(storage, pid, qty, cost);
        if (EXIT_CODE == 1) return 1;
    }

    fclose(fp);
    return 0;
};

/*
 * extract batch : pid, name, qty, cost
 *
 * from original line:
 *      <pid>###<name>@@@<qty>&&&<unit_cost>
 */ 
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
}

void price(){

};

int query(Storage* storage, char* pid){
    
    Product* product = findProduct(storage, pid);
    if(product == NULL) return 1;

    return 0;
};

#if DEBUG_FLAG == 1

void kill(){

};

#endif

int main(){

    Storage* storage = createStorage();

    char command[128];
    while(scanf("%s", command) == 1){

        if (strcmp(command, "QUIT") == 0) return 0;

        if (strcmp(command, "IMPORT") == 0){
            printf("ERR FILE_OPEN\n");
        }
        if (strcmp(command, "PRICE") == 0){
            printf("ERR NO_PRODUCT\n");
        }
        if (strcmp(command, "QUERY") == 0){
            printf("ERR NO_PRODUCT\n");
        }
        if (strcmp(command, "[Kill]") == 0){

        }
    }

    return 0;
}