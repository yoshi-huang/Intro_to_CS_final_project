#ifndef STORAGE_H
#define STORAGE_H

/* Global ID assigned to newly created stock batches. */
extern int NEXT_BATCH_ID;

/* A linked list that manages all stored products. */
typedef struct Storage {

    int count;
    struct Product* head;
    struct Product* tail;

} Storage ;

/* A product and its FIFO batch list. */
typedef struct Product {

    char pid[16];
    char name[32];
    int price;
    int stock;
    struct Batch* front;
    struct Product* next;

} Product ;

/* One FIFO stock batch. */
typedef struct Batch {
    
    int bid;
    int qty;
    int cost;
    struct Batch* next;

} Batch ;

/* One popped unit of stock returned to callers. */
typedef struct Item {
    char pid[16];
    char name[32];
    int price;
    int bid;
    int cost;
} Item ;

/*
 * Create and initialize a Storage. 
 * Return its pointer, or NULL on allocation failure.
 */
Storage* createStorage();

/*
 * Free storage and its products and batches.
 * Return 0 on success, or 1 if storage is NULL.
 */
int destroyStorage(Storage* storage);

/*
 * Add a product (ASCII ascending order) to storage. 
 * Return 0 on success, or 1 on failure.
 */
int createProduct(Storage* storage, char pid[16], char name[32]);

/*
 * Find a product by pid. 
 * Return it if found, otherwise NULL.
 */
Product* findProduct(Storage* storage, char pid[16]);

/*
 * Add a batch with quantity qty and cost cost to pid. 
 * Return 0 on success, or 1 on failure.
 */
int addBatch(Storage* storage, char pid[16], int qty, int cost);

/*
 * Pop ONE unit from pid's oldest batch. 
 * Return the resulting Item, or NULL on failure.
 */
Item* popStock(Storage* storage, char pid[16]);

#endif