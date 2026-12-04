#include <stdlib.h>
#include <string.h>

#include "carts.h"

CartList* createCartList(){

    CartList* cartlist = (CartList*)malloc(sizeof(CartList));
    if (cartlist == NULL) return NULL;

    cartlist->count = 0;
    cartlist->head = NULL;
    cartlist->tail = NULL;

    return cartlist;
};

int destroyCartList(CartList* cartlist) {

    if (cartlist == NULL) return 1;

    Cart* cart = cartlist->head;

    while (cart != NULL) {

        CartItem* cart_item = cart->front;

        while (cart_item != NULL) {
            CartItem* next_item = cart_item->next;
            free(cart_item);
            cart_item = next_item;
        }

        Cart* next_cart = cart->next;
        free(cart);
        cart = next_cart;
    }

    free(cartlist);
    return 0;
}

Cart* findCart(CartList* cartlist, char cid[16]){

    if (cartlist == NULL) return NULL;

    Cart* search = cartlist->head;

    while(search != NULL){
        if (strcmp(search->cid, cid) == 0) return search;
        search = search->next;
    }
    return NULL;
};

int removeCart(CartList* cartlist, char cid[16]){
    
    if (cartlist == NULL) return 1;

    Cart* del_cart = findCart(cartlist, cid);
    if (del_cart == NULL) return 1;

    Cart* prev = NULL;
    Cart* current = cartlist->head;

    while (current != NULL && current != del_cart) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return 1;

    // Delete the head
    if (prev == NULL) 
        cartlist->head = current->next;
    else
        prev->next = current->next;
    
    // Delete the tail
    if (current == cartlist->tail) 
        cartlist->tail = prev;

    // free CartItem
    CartItem* item = current->front;
    while (item != NULL) {
        CartItem* next = item->next;
        free(item);
        item = next;
    }

    free(current);
    cartlist->count -= 1;
    return 0;
}

int createCart(CartList* cartlist, char cid[16]){

    if (cartlist == NULL) return 1;
    if (findCart(cartlist, cid) != NULL) return 1;
    
    Cart* new_cart = (Cart*)malloc(sizeof(Cart));
    if (new_cart == NULL) return 1;

    strcpy(new_cart->cid , cid);
    new_cart->front = NULL;
    new_cart->next  = NULL;

    if(cartlist->head == NULL){
        cartlist->head = new_cart;
        cartlist->tail = new_cart;
    }else{
        cartlist->tail->next = new_cart;
        cartlist->tail       = new_cart;
    }
    cartlist->count += 1;

    return 0;
};

CartItem* findCartItem(Cart* cart, char pid[16]){

    if (cart == NULL) return NULL;

    CartItem* search = cart->front;

    while(search != NULL){
        if (strcmp(search->pid, pid) == 0) return search;
        search = search->next;
    }
    return NULL;
};

int addCartItem(CartList* cartlist, char cid[16], char pid[16], int qty){

    if (cartlist == NULL) return 1;

    Cart* cart = findCart(cartlist, cid);
    if(cart == NULL) return 1;

    CartItem* prev = NULL;
    CartItem* current = cart->front;

    // Find insertion position
    while (current != NULL) {

        // Product already exists
        if (strcmp(current->pid, pid) == 0) {
            current->qty += qty;
            return 0;
        }
        if (strcmp(current->pid, pid) > 0) break;

        prev = current;
        current = current->next;
    }

    CartItem* new_item = malloc(sizeof(*new_item));
    if (new_item == NULL) return 1;

    strcpy(new_item->pid, pid);
    new_item->qty = qty;
    new_item->next = current;

    // Insert at head / after previous node
    if (prev == NULL)
        cart->front = new_item;
    else 
        prev->next = new_item;

    return 0;
}

int removeCartItem(CartList* cartlist, char cid[16], char pid[16], int qty){

    if (cartlist == NULL) return 1;

    Cart* cart = findCart(cartlist, cid);
    if(cart == NULL) return 1;
    if(cart->front == NULL) return 0;

    CartItem* prev = NULL;
    CartItem* current = cart->front;

    // Find insertion position
    while (current != NULL) {

        // Product already exists
        if (strcmp(current->pid, pid) == 0) {
            current->qty -= qty;
            
            // check if qty < 0
            if(current->qty <= 0){

                if (prev == NULL)
                    cart->front = current->next;
                else
                    prev->next = current->next;

                free(current);
                current = NULL;
            }
            return 0;
        }
        if (strcmp(current->pid, pid) > 0) break;

        prev = current;
        current = current->next;
    }

    // PID does not exist in Cart
    return 0;
}

int popCart(CartList* cartlist, char cid[16], char* pid){
    
    if (cartlist == NULL) return 1;
    
    Cart* cart = findCart(cartlist, cid);
    if (cart == NULL) return 1;

    CartItem* cart_front = cart->front;
    if (cart_front == NULL) return 1;

    strcpy(pid , cart_front->pid);
    cart_front->qty -= 1;

    // dequeue this cart_item
    if (cart_front->qty == 0){
        cart->front = cart_front->next;
        free(cart_front);
    }
    return 0;
};