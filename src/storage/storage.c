#include <stdlib.h>
#include <string.h>

#include "storage.h"

Storage* createStorage(){

    Storage* storage = (Storage*)malloc(sizeof(Storage));
    if (storage == NULL) return NULL;

    storage->next_batch_id = 1;
    storage->count = 0;
    storage->head = NULL;
    storage->tail = NULL;

    return storage;
};

int destroyStorage(Storage* storage) {

    if (storage == NULL) return 1;

    Product* product = storage->head;

    while (product != NULL) {

        Batch* batch = product->front;

        while (batch != NULL) {
            Batch* next_batch = batch->next;
            free(batch);
            batch = next_batch;
        }

        Product* next_product = product->next;
        free(product);
        product = next_product;
    }

    free(storage);
    return 0;
}

int createProduct(Storage* storage, char pid[16], char name[32]){

    if (storage == NULL) return 1;

    Product* prev = NULL;
    Product* current = storage->head;

    // Find insertion position
    while (current != NULL) {

        if (strcmp(current->pid, pid) == 0) {
            return 1;
        }
        if (strcmp(current->pid, pid) > 0) break;

        prev = current;
        current = current->next;
    }

    Product* new_product = (Product*)malloc(sizeof(Product));
    if (new_product == NULL) return 1;

    strcpy(new_product->pid, pid);
    strcpy(new_product->name, name);
    new_product->price = -1;
    new_product->stock =  0;
    new_product->front = NULL;
    new_product->next = current;

    // Insert at head / after previous node
    if (prev == NULL)
        storage->head = new_product;
    else
        prev->next = new_product;

    if (current == NULL)
        storage->tail = new_product;

    if (storage->tail == NULL)
        storage->tail = new_product;

    storage->count += 1;

    return 0;
}

Product* findProduct(Storage* storage, char pid[16]){

    if (storage == NULL) return NULL;

    Product* search = storage->head;

    while(search != NULL){
        if (strcmp(search->pid, pid) == 0) return search;
        search = search->next;
    }
    return NULL;
};

Batch* addBatch(Storage* storage, char pid[16], int qty, int cost){

    if (storage == NULL) return NULL;

    Product* product = findProduct(storage, pid);
    if (product == NULL) return NULL;

    Batch* batch = (Batch*)malloc(sizeof(Batch));
    if (batch == NULL) return NULL;

    batch->bid = storage->next_batch_id;
    batch->qty  = qty;
    batch->cost = cost;
    batch->next = NULL;

    storage->next_batch_id += 1;

    // enqueue this batch
    Batch* product_rear = product->front;
    if (product_rear == NULL) 
        product->front = batch;
    else {
        while (product_rear->next != NULL) product_rear = product_rear->next;
        product_rear->next = batch;
    }
    product->stock += qty;

    return batch;
};

Item* popStock(Storage* storage, char pid[16]){

    if (storage == NULL) return NULL;

    Product* product = findProduct(storage, pid);
    if (product == NULL) return NULL;

    Batch* product_front = product->front;
    if (product_front == NULL) return NULL;

    int cost = product_front->cost;
    int bid  = product_front->bid;

    // createItem
    if (product->price < 0) return NULL;
    
    Item* item = (Item*)malloc(sizeof(Item));
    if (item == NULL) return NULL;

    strcpy(item->pid , product->pid );
    strcpy(item->name, product->name);
    item->price = product->price;
    item->bid   = bid;
    item->cost  = cost;

    product_front->qty -= 1;
    product->stock     -= 1;

    // dequeue this batch
    if (product_front->qty == 0){
        product->front = product_front->next;
        free(product_front);
    }
    
    return item;
};