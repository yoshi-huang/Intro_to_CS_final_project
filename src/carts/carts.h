#ifndef CARTS_H
#define CARTS_H

typedef struct CartList{

    int count;
    struct Cart* head;
    struct Cart* tail;

} CartList ;

typedef struct Cart{

    char cid[16];
    struct CartItem* front;
    struct Cart* next;

} Cart ;

// sort from ASCII
typedef struct CartItem{

    char pid[16];
    int qty;
    struct CartItem* next;

} CartItem ;

CartList* createCartList();

int destroyCartList(CartList* cartlist);

Cart* findCart(CartList* cartlist, char cid[16]);

int removeCart(CartList* cartlist, char cid[16]);

int createCart(CartList* cartlist, char cid[16]);

CartItem* findCartItem(Cart* cart, char pid[16]);

/*
 * Does not check storage (assume pid exist)
 */
int addCartItem(CartList* cartlist, char cid[16], char pid[16], int qty);

// return pid
int popCart(CartList* cartlist, char cid[16], char* pid);

#endif