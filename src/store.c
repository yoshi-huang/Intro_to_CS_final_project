#include "store.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Batch {
    int batch_id;
    int qty;
    int unit_cost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char id[16];
    char *name;
    int price;
    Batch *head;
    Batch *tail;
    struct Product *next;
} Product;

typedef struct CartItem {
    char pid[16];
    int qty;
    struct CartItem *next;
} CartItem;

typedef struct Cart {
    char cid[16];
    CartItem *head;
    CartItem *tail;
    struct Cart *next;
} Cart;

typedef struct Promo {
    int active;
    char a[16];
    int n;
    char b[16];
    int p;
} Promo;

typedef struct GiftChoice {
    char pid[16];
    int unit_cost;
} GiftChoice;

static Product *products = NULL;
static Cart *carts = NULL;
static Promo promo = {0};
static int next_batch_id = 1;
static int revenue_total = 0;
static int cogs_total = 0;
static int gift_cost_total = 0;

static char *dup_string(const char *src)
{
    size_t len = strlen(src) + 1;
    char *copy = malloc(len);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, src, len);
    return copy;
}

static void trim_newline(char *line)
{
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[--len] = '\0';
    }
}

static void free_batches(Batch *head)
{
    Batch *cur = head;
    while (cur != NULL) {
        Batch *next = cur->next;
        free(cur);
        cur = next;
    }
}

static void free_cart_items(CartItem *head)
{
    CartItem *cur = head;
    while (cur != NULL) {
        CartItem *next = cur->next;
        free(cur);
        cur = next;
    }
}

static void free_products(void)
{
    Product *cur = products;
    while (cur != NULL) {
        Product *next = cur->next;
        free_batches(cur->head);
        free(cur->name);
        free(cur);
        cur = next;
    }
    products = NULL;
}

static void free_carts(void)
{
    Cart *cur = carts;
    while (cur != NULL) {
        Cart *next = cur->next;
        free_cart_items(cur->head);
        free(cur);
        cur = next;
    }
    carts = NULL;
}

void store_free(void)
{
    free_carts();
    free_products();
    promo.active = 0;
    promo.a[0] = '\0';
    promo.b[0] = '\0';
    promo.n = 0;
    promo.p = 0;
    next_batch_id = 1;
    revenue_total = 0;
    cogs_total = 0;
    gift_cost_total = 0;
}

static Product *find_product(const char *pid)
{
    Product *cur = products;
    while (cur != NULL) {
        if (strcmp(cur->id, pid) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

static Cart *find_cart(const char *cid)
{
    Cart *cur = carts;
    while (cur != NULL) {
        if (strcmp(cur->cid, cid) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

static void insert_product_sorted(Product *product)
{
    Product *prev = NULL;
    Product *cur = products;

    while (cur != NULL && strcmp(cur->id, product->id) < 0) {
        prev = cur;
        cur = cur->next;
    }

    product->next = cur;
    if (prev == NULL) {
        products = product;
    } else {
        prev->next = product;
    }
}

static Product *create_product(const char *pid, const char *name)
{
    Product *product = calloc(1, sizeof(*product));
    if (product == NULL) {
        return NULL;
    }

    snprintf(product->id, sizeof(product->id), "%s", pid);
    product->name = dup_string(name);
    if (product->name == NULL) {
        free(product);
        return NULL;
    }
    product->price = -1;
    product->head = NULL;
    product->tail = NULL;
    product->next = NULL;

    insert_product_sorted(product);
    return product;
}

static int product_stock(const Product *product)
{
    int total = 0;
    Batch *cur = product->head;
    while (cur != NULL) {
        total += cur->qty;
        cur = cur->next;
    }
    return total;
}

static int product_value(const Product *product)
{
    int total = 0;
    Batch *cur = product->head;
    while (cur != NULL) {
        total += cur->qty * cur->unit_cost;
        cur = cur->next;
    }
    return total;
}

static CartItem *find_cart_item(Cart *cart, const char *pid)
{
    CartItem *cur = cart->head;
    while (cur != NULL) {
        if (strcmp(cur->pid, pid) == 0) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

static int cart_item_quantity(const Cart *cart, const char *pid)
{
    CartItem *cur = cart->head;
    int total = 0;
    while (cur != NULL) {
        if (strcmp(cur->pid, pid) == 0) {
            total += cur->qty;
        }
        cur = cur->next;
    }
    return total;
}

static Cart *create_cart(const char *cid)
{
    Cart *cart = calloc(1, sizeof(*cart));
    if (cart == NULL) {
        return NULL;
    }

    snprintf(cart->cid, sizeof(cart->cid), "%s", cid);
    cart->head = NULL;
    cart->tail = NULL;
    cart->next = NULL;

    if (carts == NULL) {
        carts = cart;
    } else {
        Cart *last = carts;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = cart;
    }
    return cart;
}

static void remove_cart(Cart *cart)
{
    Cart *prev = NULL;
    Cart *cur = carts;

    while (cur != NULL) {
        if (cur == cart) {
            if (prev == NULL) {
                carts = cur->next;
            } else {
                prev->next = cur->next;
            }
            free_cart_items(cur->head);
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

static void add_cart_item(Cart *cart, const char *pid, int qty)
{
    CartItem *item = calloc(1, sizeof(*item));
    if (item == NULL) {
        return;
    }

    snprintf(item->pid, sizeof(item->pid), "%s", pid);
    item->qty = qty;
    item->next = NULL;

    if (cart->tail == NULL) {
        cart->head = item;
        cart->tail = item;
    } else {
        cart->tail->next = item;
        cart->tail = item;
    }
}

static int compare_cart_items_by_pid(const void *lhs, const void *rhs)
{
    const CartItem *const *left = lhs;
    const CartItem *const *right = rhs;
    return strcmp((*left)->pid, (*right)->pid);
}

static void append_batch(Product *product, int batch_id, int qty, int unit_cost)
{
    Batch *batch = calloc(1, sizeof(*batch));
    if (batch == NULL) {
        return;
    }

    batch->batch_id = batch_id;
    batch->qty = qty;
    batch->unit_cost = unit_cost;
    batch->next = NULL;

    if (product->tail == NULL) {
        product->head = batch;
        product->tail = batch;
    } else {
        product->tail->next = batch;
        product->tail = batch;
    }
}

static void drop_batch(Product *product, Batch *batch)
{
    Batch *prev = NULL;
    Batch *cur = product->head;

    while (cur != NULL && cur != batch) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        return;
    }

    if (prev == NULL) {
        product->head = batch->next;
    } else {
        prev->next = batch->next;
    }
    if (product->tail == batch) {
        product->tail = prev;
    }
    free(batch);
    if (product->head == NULL) {
        product->tail = NULL;
    }
}

static Product *choose_best_gift_product(void)
{
    Product *best = NULL;
    int best_margin = INT_MAX;

    for (Product *cur = products; cur != NULL; cur = cur->next) {
        if (cur->price < 0 || cur->head == NULL || product_stock(cur) <= 0) {
            continue;
        }
        int margin = cur->price - cur->head->unit_cost;
        if (best == NULL || margin < best_margin || (margin == best_margin && strcmp(cur->id, best->id) < 0)) {
            best = cur;
            best_margin = margin;
        }
    }
    return best;
}

static void print_query(const Product *product)
{
    printf("QUERY %s %s price=", product->id, product->name);
    if (product->price < 0) {
        printf("none");
    } else {
        printf("%d", product->price);
    }
    printf(" stock=%d\n", product_stock(product));

    if (product_stock(product) == 0) {
        return;
    }

    for (Batch *cur = product->head; cur != NULL; cur = cur->next) {
        printf("  #%d qty=%d cost=%d\n", cur->batch_id, cur->qty, cur->unit_cost);
    }
}

static void print_report(void)
{
    Product *cur = products;
    while (cur != NULL) {
        if (product_stock(cur) > 0) {
            printf("  %s stock=%d value=%d\n", cur->id, product_stock(cur), product_value(cur));
        }
        cur = cur->next;
    }

    printf("REVENUE %d\n", revenue_total);
    printf("COGS %d\n", cogs_total);
    printf("GIFTCOST %d\n", gift_cost_total);
    printf("PROFIT %d\n", revenue_total - cogs_total - gift_cost_total);
}

static void execute_import(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }

    int count = 0;
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char *sep1, *sep2, *sep3;
        char *pid, *name, *qty_txt, *cost_txt, *end;
        long qty, cost;
        Product *product;
        Batch *batch;

        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }

        sep1 = strstr(line, "###");
        if (sep1 == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        sep2 = strstr(sep1 + 3, "@@@");
        if (sep2 == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        sep3 = strstr(sep2 + 3, "&&&");
        if (sep3 == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }

        *sep1 = '\0';
        *sep2 = '\0';
        *sep3 = '\0';

        pid = line;
        name = sep1 + 3;
        qty_txt = sep2 + 3;
        cost_txt = sep3 + 3;

        qty = strtol(qty_txt, &end, 10);
        if (end == qty_txt || qty < 1 || qty > 1000) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        cost = strtol(cost_txt, &end, 10);
        if (end == cost_txt || cost < 1 || cost > 10000) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }

        product = find_product(pid);
        if (product == NULL) {
            product = create_product(pid, name);
            if (product == NULL) {
                fclose(fp);
                printf("ERR FILE_OPEN\n");
                return;
            }
        }

        batch = calloc(1, sizeof(*batch));
        if (batch == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        batch->batch_id = next_batch_id++;
        batch->qty = (int)qty;
        batch->unit_cost = (int)cost;
        batch->next = NULL;

        if (product->tail == NULL) {
            product->head = batch;
            product->tail = batch;
        } else {
            product->tail->next = batch;
            product->tail = batch;
        }
        count++;
    }

    fclose(fp);
    printf("OK IMPORT %d\n", count);
}

static void execute_price(const char *pid, int price)
{
    Product *product = find_product(pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    product->price = price;
    printf("OK PRICE %s %d\n", pid, price);
}

static void execute_promo(const char *a, int n, const char *b, int p)
{
    promo.active = 1;
    snprintf(promo.a, sizeof(promo.a), "%s", a);
    promo.n = n;
    snprintf(promo.b, sizeof(promo.b), "%s", b);
    promo.p = p;
    printf("OK PROMO\n");
}

static void execute_cart(const char *cid)
{
    if (find_cart(cid) != NULL) {
        return;
    }
    if (create_cart(cid) == NULL) {
        return;
    }
    printf("OK CART %s\n", cid);
}

static void execute_add(const char *cid, const char *pid, int qty)
{
    Cart *cart = find_cart(cid);
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return;
    }
    Product *product = find_product(pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }

    CartItem *item = find_cart_item(cart, pid);
    if (item == NULL) {
        add_cart_item(cart, pid, qty);
    } else {
        item->qty += qty;
    }
    printf("OK ADD %s %s %d\n", cid, pid, cart_item_quantity(cart, pid));
}

static void execute_query(const char *pid)
{
    Product *product = find_product(pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return;
    }
    print_query(product);
}

static void execute_report(void)
{
    printf("REPORT\n");
    print_report();
}

static void execute_save(const char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }

    int product_count = 0;
    for (Product *p = products; p != NULL; p = p->next) {
        product_count++;
    }

    int batch_count = 0;
    for (Product *p = products; p != NULL; p = p->next) {
        for (Batch *b = p->head; b != NULL; b = b->next) {
            if (b->qty > 0) {
                batch_count++;
            }
        }
    }

    fprintf(fp, "NEXT_BATCH %d\n", next_batch_id);
    fprintf(fp, "PRODUCTS %d\n", product_count);
    for (Product *p = products; p != NULL; p = p->next) {
        fprintf(fp, "%s %d\n", p->id, (p->price < 0 ? -1 : p->price));
        fprintf(fp, "%s\n", p->name);
    }
    fprintf(fp, "PROMO %d\n", promo.active ? 1 : 0);
    if (promo.active) {
        fprintf(fp, "%s %d %s %d\n", promo.a, promo.n, promo.b, promo.p);
    }
    fprintf(fp, "TOTALS %d %d %d\n", revenue_total, cogs_total, gift_cost_total);
    fprintf(fp, "BATCHES %d\n", batch_count);
    for (Product *p = products; p != NULL; p = p->next) {
        for (Batch *b = p->head; b != NULL; b = b->next) {
            if (b->qty > 0) {
                fprintf(fp, "%s %d %d %d\n", p->id, b->batch_id, b->qty, b->unit_cost);
            }
        }
    }

    fclose(fp);
    printf("OK SAVE\n");
}

static void execute_load(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("ERR FILE_OPEN\n");
        return;
    }

    char line[256];
    int saved_next_batch = 1;
    int product_count = 0;
    int promo_count = 0;
    int saved_revenue = 0;
    int saved_cogs = 0;
    int saved_gift_cost = 0;
    int batch_count = 0;

    free_carts();
    free_products();
    promo.active = 0;
    promo.a[0] = '\0';
    promo.b[0] = '\0';
    promo.n = 0;
    promo.p = 0;

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    trim_newline(line);
    if (sscanf(line, "NEXT_BATCH %d", &saved_next_batch) != 1) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    next_batch_id = saved_next_batch;

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    trim_newline(line);
    if (sscanf(line, "PRODUCTS %d", &product_count) != 1) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }

    for (int i = 0; i < product_count; ++i) {
        char pid[16];
        int price = -1;
        char name[128];
        if (fgets(line, sizeof(line), fp) == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        trim_newline(line);
        if (sscanf(line, "%15s %d", pid, &price) != 2) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        if (fgets(name, sizeof(name), fp) == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        trim_newline(name);

        Product *product = create_product(pid, name);
        if (product == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        product->price = price;
    }

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    trim_newline(line);
    if (sscanf(line, "PROMO %d", &promo_count) != 1) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    if (promo_count == 1) {
        char a[16], b[16];
        int n = 0, p = 0;
        if (fgets(line, sizeof(line), fp) == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        trim_newline(line);
        if (sscanf(line, "%15s %d %15s %d", a, &n, b, &p) != 4) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        promo.active = 1;
        snprintf(promo.a, sizeof(promo.a), "%s", a);
        promo.n = n;
        snprintf(promo.b, sizeof(promo.b), "%s", b);
        promo.p = p;
    }

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    trim_newline(line);
    if (sscanf(line, "TOTALS %d %d %d", &saved_revenue, &saved_cogs, &saved_gift_cost) != 3) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    revenue_total = saved_revenue;
    cogs_total = saved_cogs;
    gift_cost_total = saved_gift_cost;

    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }
    trim_newline(line);
    if (sscanf(line, "BATCHES %d", &batch_count) != 1) {
        fclose(fp);
        printf("ERR FILE_OPEN\n");
        return;
    }

    for (int i = 0; i < batch_count; ++i) {
        char pid[16];
        int bid = 0, qty = 0, cost = 0;
        if (fgets(line, sizeof(line), fp) == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        trim_newline(line);
        if (sscanf(line, "%15s %d %d %d", pid, &bid, &qty, &cost) != 4) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        Product *product = find_product(pid);
        if (product == NULL) {
            fclose(fp);
            printf("ERR FILE_OPEN\n");
            return;
        }
        append_batch(product, bid, qty, cost);
    }

    fclose(fp);
    printf("OK LOAD\n");
}

static void execute_checkout(const char *cid)
{
    Cart *cart = find_cart(cid);
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return;
    }

    int item_count = 0;
    for (CartItem *cur = cart->head; cur != NULL; cur = cur->next) {
        item_count++;
    }
    if (item_count == 0) {
        remove_cart(cart);
        return;
    }

    CartItem **items = malloc((size_t)item_count * sizeof(*items));
    if (items == NULL) {
        remove_cart(cart);
        return;
    }
    int idx = 0;
    for (CartItem *cur = cart->head; cur != NULL; cur = cur->next) {
        items[idx++] = cur;
    }
    qsort(items, (size_t)item_count, sizeof(*items), compare_cart_items_by_pid);

    int total = 0;
    int cost = 0;
    for (int i = 0; i < item_count; ++i) {
        Product *product = find_product(items[i]->pid);
        if (product == NULL) {
            printf("ERR NO_PRODUCT\n");
            free(items);
            remove_cart(cart);
            return;
        }
        if (product->price < 0) {
            printf("ERR NO_PRICE\n");
            free(items);
            remove_cart(cart);
            return;
        }
        if (product_stock(product) < items[i]->qty) {
            printf("ERR INSUFFICIENT %s\n", items[i]->pid);
            free(items);
            remove_cart(cart);
            return;
        }

        int percent = 100;
        if (promo.active && strcmp(items[i]->pid, promo.b) == 0 && cart_item_quantity(cart, promo.a) >= promo.n) {
            percent = promo.p;
        }
        total += (product->price * items[i]->qty * percent + 50) / 100;
    }

    for (int i = 0; i < item_count; ++i) {
        Product *product = find_product(items[i]->pid);
        int remaining = items[i]->qty;
        Batch *prev = NULL;
        Batch *cur = product->head;
        while (cur != NULL && remaining > 0) {
            int take = cur->qty < remaining ? cur->qty : remaining;
            cost += take * cur->unit_cost;
            cur->qty -= take;
            remaining -= take;
            if (cur->qty == 0) {
                Batch *next = cur->next;
                if (prev == NULL) {
                    product->head = next;
                } else {
                    prev->next = next;
                }
                if (product->tail == cur) {
                    product->tail = prev;
                }
                free(cur);
                cur = next;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
    }

    int gifts_needed = total / 1000;
    int gift_cost_for_checkout = 0;
    int gifts_given = 0;
    int short_count = 0;
    GiftChoice *gifts = NULL;
    if (gifts_needed > 0) {
        gifts = calloc((size_t)gifts_needed, sizeof(*gifts));
        if (gifts == NULL) {
            free(items);
            remove_cart(cart);
            return;
        }
    }

    while (gifts_needed > 0) {
        Product *gift_product = choose_best_gift_product();
        if (gift_product == NULL) {
            short_count = gifts_needed;
            break;
        }

        Batch *gift_batch = gift_product->head;
        if (gift_batch == NULL) {
            short_count = gifts_needed;
            break;
        }

        snprintf(gifts[gifts_given].pid, sizeof(gifts[gifts_given].pid), "%s", gift_product->id);
        gifts[gifts_given].unit_cost = gift_batch->unit_cost;
        gifts_given++;
        gift_cost_for_checkout += gift_batch->unit_cost;
        gifts_needed--;

        gift_batch->qty--;
        if (gift_batch->qty == 0) {
            drop_batch(gift_product, gift_batch);
        }
    }

    printf("RECEIPT %s\n", cid);
    for (int i = 0; i < item_count; ++i) {
        Product *product = find_product(items[i]->pid);
        int percent = 100;
        if (promo.active && strcmp(items[i]->pid, promo.b) == 0 && cart_item_quantity(cart, promo.a) >= promo.n) {
            percent = promo.p;
        }
        int subtotal = (product->price * items[i]->qty * percent + 50) / 100;
        if (percent == 100) {
            printf("  %s x%d @%d = %d\n", items[i]->pid, items[i]->qty, product->price, subtotal);
        } else {
            printf("  %s x%d @%d *%d%% = %d\n", items[i]->pid, items[i]->qty, product->price, percent, subtotal);
        }
    }
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);

    if (gifts_given == 0) {
        printf("GIFT none\n");
    } else {
        for (int i = 0; i < gifts_given; ++i) {
            printf("GIFT %s @%d\n", gifts[i].pid, gifts[i].unit_cost);
        }
    }
    if (short_count > 0) {
        printf("GIFT_SHORT %d\n", short_count);
    }

    int profit = total - cost - gift_cost_for_checkout;
    printf("PROFIT %d\n", profit);

    revenue_total += total;
    cogs_total += cost;
    gift_cost_total += gift_cost_for_checkout;
    free(items);
    free(gifts);
    remove_cart(cart);
}

int handle_command(const char *line)
{
    if (strncmp(line, "IMPORT ", 7) == 0) {
        char fname[128];
        if (sscanf(line, "IMPORT %127s", fname) == 1) {
            execute_import(fname);
        }
        return 0;
    }

    if (strncmp(line, "PRICE ", 6) == 0) {
        char pid[16];
        int price = 0;
        if (sscanf(line, "PRICE %15s %d", pid, &price) == 2) {
            execute_price(pid, price);
        }
        return 0;
    }

    if (strncmp(line, "PROMO ", 6) == 0) {
        char a[16], b[16];
        int n = 0, p = 0;
        if (sscanf(line, "PROMO %15s %d %15s %d", a, &n, b, &p) == 4) {
            execute_promo(a, n, b, p);
        }
        return 0;
    }

    if (strncmp(line, "CART ", 5) == 0) {
        char cid[16];
        if (sscanf(line, "CART %15s", cid) == 1) {
            execute_cart(cid);
        }
        return 0;
    }

    if (strncmp(line, "ADD ", 4) == 0) {
        char cid[16], pid[16];
        int qty = 0;
        if (sscanf(line, "ADD %15s %15s %d", cid, pid, &qty) == 3) {
            execute_add(cid, pid, qty);
        }
        return 0;
    }

    if (strncmp(line, "CHECKOUT ", 9) == 0) {
        char cid[16];
        if (sscanf(line, "CHECKOUT %15s", cid) == 1) {
            execute_checkout(cid);
        }
        return 0;
    }

    if (strncmp(line, "QUERY ", 6) == 0) {
        char pid[16];
        if (sscanf(line, "QUERY %15s", pid) == 1) {
            execute_query(pid);
        }
        return 0;
    }

    if (strcmp(line, "REPORT") == 0) {
        execute_report();
        return 0;
    }

    if (strncmp(line, "SAVE ", 5) == 0) {
        char fname[128];
        if (sscanf(line, "SAVE %127s", fname) == 1) {
            execute_save(fname);
        }
        return 0;
    }

    if (strncmp(line, "LOAD ", 5) == 0) {
        char fname[128];
        if (sscanf(line, "LOAD %127s", fname) == 1) {
            execute_load(fname);
        }
        return 0;
    }

    if (strcmp(line, "QUIT") == 0) {
        printf("BYE\n");
        return 1;
    }

    return 0;
}
