#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "carts.h"
#include "../storage/storage.h"
#include "../config.h"

void carts(CartList* cartlist,char cid[16]){
    int EXIT_CODE = createCart(cartlist, cid);
    if(EXIT_CODE == 0)
        printf("OK CART %s\n", cid);
    else 
        printf("ERR CART_ALREADY_EXIST\n");
}

void add(Storage* storage, CartList* cartlist, char cid[16], char pid[16], int qty){

    Cart* cart = findCart(cartlist, cid);

    if (cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    if (findProduct(storage, pid) == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    int EXIT_CODE = addCartItem(cartlist, cid, pid, qty);
    if (EXIT_CODE == 0){
        int total = findCartItem(cart, pid)->qty;
        printf("OK ADD %s %s %d\n", cid, pid, total);
    }
}

void remove_cartitem(Storage* storage, CartList* cartlist, char cid[16], char pid[16], int qty){
    
    Cart* cart = findCart(cartlist, cid);

    if (cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }
    if (findProduct(storage, pid) == NULL){
        printf("ERR NO_PRODUCT\n");
        return;
    }

    int EXIT_CODE = removeCartItem(cartlist, cid, pid, qty);
    if (EXIT_CODE == 0){
        CartItem* item = findCartItem(cart, pid);
        int total = 0;
        if (item != NULL) total = item->qty;
        printf("OK REMOVE %s %s %d\n", cid, pid, total);
    }
}

#if DEBUG_FLAG == 1
void checkCart(CartList* cartlist, char cid[16]){

    Cart* cart = findCart(cartlist, cid);
    if (cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }

    printf("[DEBUG] [CheckCart] %s\n", cid);

    CartItem* current = cart->front;
    while (current != NULL) {
        printf("  #%-8s %d\n", current->pid, current->qty);
        current = current->next;
    }
}
#endif