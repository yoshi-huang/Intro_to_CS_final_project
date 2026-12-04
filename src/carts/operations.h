#ifndef CARTS_OPERATION_H
#define CARTS_OPERATION_H

#include "carts.h"
#include "../storage/storage.h"
#include "../config.h"

/* Create a cart and report the result. */
void carts(CartList* cartlist,char cid[16]);

/* Add qty units of pid to cid and report the result. */
void add(Storage* storage, CartList* cartlist, char cid[16], char pid[16], int qty);

/* Remove qty units of pid from cid and report the remaining quantity. */
void remove_cartitem(Storage* storage, CartList* cartlist, char cid[16], char pid[16], int qty);

#if DEBUG_FLAG == 1
/* Print all cart items for cid as debug output. */
void checkCart(CartList* cartlist, char cid[16]);
#endif

#endif