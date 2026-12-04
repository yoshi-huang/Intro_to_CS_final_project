#ifndef CARTS_OPERATION_H
#define CARTS_OPERATION_H

#include "carts.h"
#include "../storage/storage.h"
#include "../config.h"

void carts(CartList* cartlist,char cid[16]);
void add(Storage* storage, CartList* cartlist, char cid[16], char pid[16], int qty);

#if DEBUG_FLAG == 1
void checkCart(CartList* cartlist, char cid[16]);
#endif

#endif