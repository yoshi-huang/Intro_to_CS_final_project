#ifndef SL_OPERATION_H
#define SL_OPERATION_H

#include "../promotion/promotion.h"
#include "../storage/storage.h"
#include "../carts/carts.h"
#include "../finance/finance.h"

void save(char file_path[128], 
    Storage* storage, Promotion* promotion, Finance* finance);

void load(char file_path[128], 
    Storage** storage, CartList** cartlist,
    Promotion* promotion, Finance* finance);

#endif