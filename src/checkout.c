#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "promotion/promotion.h"
#include "storage/storage.h"
#include "carts/carts.h"
#include "finance/finance.h"

#define round(x) (int)(((x) + 0.0) + 0.5)

void checkout(Storage* storage, 
              CartList* cartlist, 
              Promotion* promotion, 
              Finance*   finance,
              char cid[16]
            ){

    // ------ finance and output variables ------
    int revenue = 0;
    int cogs = 0;
    int gift_cost = 0;


    // ------ step 01: validity check ------
    
    // check cart validity
    Cart* cart = findCart(cartlist, cid);
    if(cart == NULL){
        printf("ERR NO_CART\n");
        return;
    }

    if(cart->front == NULL){
        // printf("ERR NO_CARTITEM\n");
        return;
    }

    // check product validity
    CartItem* cart_item = cart->front;
    while(cart_item != NULL){
        
        // check product existence
        Product* product = findProduct(storage, cart_item->pid);
        if(product == NULL){
            printf("ERR NO_PRODUCT\n");
            removeCart(cartlist, cid); 
            return;
        }
        if(product->price == -1){
            printf("ERR NO_PRICE\n");
            removeCart(cartlist, cid); 
            return;
        }
        if(product->stock < cart_item->qty){
            printf("ERR INSUFFICIENT %s\n", cart_item->pid);
            removeCart(cartlist, cid); 
            return;
        }
        cart_item = cart_item->next;
    }
    printf("RECEIPT %s\n", cid);


    // ------ step 02, 03: checkout ------

    cart_item = cart->front;
    while(cart_item != NULL){
        
        int price = findProduct(storage, cart_item->pid)->price;
        double subtotal = 0;

        // check promotion
        int discount = 100;
        if(strcmp(cart_item->pid, promotion->pid_B) == 0){
            CartItem* it = findCartItem(cart, promotion->pid_A);
            if(it != NULL){
                int count = it->qty;
                if (count >= promotion->count) discount = promotion->discount;
            }
        }

        // retrieve from stock
        for (int i=0; i<cart_item->qty; i++){
            
            Item* item = popStock(storage, cart_item->pid);
            
            subtotal += discount*(item->price)/100.0;
            cogs += item->cost;
            
            free(item);
        }

        // financial record
        revenue += round(subtotal);

        printf("  %s x%d @%d ", cart_item->pid, cart_item->qty, price);

        if(discount == 100)
            printf("= %d\n", (int)subtotal);
        else
            printf("*%d%% = %d\n", discount, round(subtotal));

        cart_item = cart_item->next;
    }
    printf("TOTAL %d\n", revenue);
    printf("COST %d\n", cogs);

    // ------ step 04: gift ------

    int quota = revenue / 1000;

    if (quota == 0) printf("GIFT none\n");
    else
    for(int i=quota; i>0; i--){

        char gift_id[16] = {0};
        int gross_profit = 2147483647;

        Product* product = storage->head;
        while(product != NULL){
        
            if (product->front == NULL || product->price == -1){
                product = product->next;
                continue;
            }
            // ASCII sorted
            if(product->price - product->front->cost < gross_profit){
                strcpy(gift_id, product->pid);
                gross_profit = product->price - product->front->cost;
            }
            product = product->next;
        }

        if(strcmp(gift_id, "\0") == 0){
            if(i == quota) printf("GIFT none\n");
            printf("GIFT_SHORT %d\n", i);
            break;
        }

        // financial record
        Item* item = popStock(storage, gift_id);
        gift_cost += item->cost;
        printf("GIFT %s @%d\n", item->pid, item->cost);

        free(item);
    }

    // ------ step 05: financial record ------
    int profit = revenue - cogs - gift_cost;

    finance->revenue   += revenue;
    finance->cogs      += cogs;
    finance->gift_cost += gift_cost;

    printf("PROFIT %d\n", profit);
    removeCart(cartlist, cid);
};