#ifndef PROMOTION_H
#define PROMOTION_H

/* Promotion rule for a pair of products. */
typedef struct Promotion{

    char pid_A[16];
    char pid_B[16];
    int count;
    int discount;

} Promotion ;

#endif