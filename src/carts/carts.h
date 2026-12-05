#ifndef CARTS_H
#define CARTS_H

/* A linked list that manages all carts. */
typedef struct CartList{

    int count;
    struct Cart* head;
    struct Cart* tail;

} CartList ;

/* One customer's cart and its product item list. */
typedef struct Cart{

    char cid[16];
    struct CartItem* front;
    struct Cart* next;

} Cart ;

/* One product and its quantity in a cart, sorted by ASCII PID. */
typedef struct CartItem{

    char pid[16];
    int qty;
    struct CartItem* next;

} CartItem ;

/*
 * Create and initialize a CartList.
 * Return its pointer, or NULL on allocation failure.
 */
CartList* createCartList();

/*
 * Free all carts and cart items.
 * Return 0 on success, or 1 if cartlist is NULL.
 */
int destroyCartList(CartList* cartlist);

/*
 * Find a cart by cid.
 * Return it if found, otherwise NULL.
 */
Cart* findCart(CartList* cartlist, char cid[16]);

/*
 * Remove cid and all of its cart items.
 * Return 0 on success, or 1 on failure.
 */
int removeCart(CartList* cartlist, char cid[16]);

/*
 * Create a cart with cid.
 * Return 0 on success, or 1 on failure.
 */
int createCart(CartList* cartlist, char cid[16]);

/*
 * Find a cart item by pid.
 * Return it if found, otherwise NULL.
 */
CartItem* findCartItem(Cart* cart, char pid[16]);

/*
 * Add qty units of pid (ASCII ascending order) to a cart.
 * This function does not check storage; assume pid exists.
 * Return 0 on success, or 1 on failure.
 */
int addCartItem(CartList* cartlist, char cid[16], char pid[16], int qty);

/*
 * Remove qty units of pid from a cart.
 * Remove the CartItem if its remaining quantity is zero or less.
 * Return 0 on success, or 1 if the cart, item, or arguments are invalid.
 */
int removeCartItem(CartList* cartlist, char cid[16], char pid[16], int qty);

/*
 * Remove qty units of pid from a cart.
 * Remove the CartItem if its remaining quantity is zero or less.
 * Return 0 on success, or 1 if the cart, item, or arguments are invalid.
 */
int popCart(CartList* cartlist, char cid[16], char pid[16]);

#endif