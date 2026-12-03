
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Linked List
typedef struct N {
    int id, qty;
    float price;
    char name[30];
    struct N *next;
} N;

// Structure for Binary Search Tree
typedef struct T {
    N *p;
    struct T *l, *r;
} T;

N *head = NULL;
T *root = NULL;

// Insert Product into BST
T *insert(T *t, N *n) {
    if (!t) {
        t = malloc(sizeof(T));
        t->p = n;
        t->l = t->r = NULL;
        return t;
    }

    if (n->id < t->p->id)
        t->l = insert(t->l, n);
    else
        t->r = insert(t->r, n);

    return t;
}

// Search Product by ID
N *findId(T *t, int id) {
    while (t && t->p->id != id)
        t = id < t->p->id ? t->l : t->r;

    return t ? t->p : NULL;
}

// Search Product by Name
N *findName(char *s) {
    N *c = head;

    while (c && strcmp(c->name, s))
        c = c->next;

    return c;
}

// Delete Node from BST
T *removeT(T *t, int id) {
    T *c;
    if (!t) return NULL;

    if (id < t->p->id)
        t->l = removeT(t->l, id);
    else if (id > t->p->id)
        t->r = removeT(t->r, id);
    else {
        if (!t->l || !t->r) {
            c = t->l ? t->l : t->r;
            free(t);
            return c;
        }

        c = t->r;
        while (c->l) c = c->l;

        t->p = c->p;
        t->r = removeT(t->r, c->p->id);
    }
    return t;
}

// Display Product Details
void show(N *n) {
    printf("ID:%d  Name:%s  Qty:%d  Price:%.2f\n",
           n->id, n->name, n->qty, n->price);
}

// Display BST in Sorted Order
void inorder(T *t) {
    if (t) {
        inorder(t->l);
        show(t->p);
        inorder(t->r);
    }
}

// Add New Product
void add() {
    N *n = malloc(sizeof(N));

    printf("ID Name Qty Price: ");
    scanf("%d %29s %d %f",
          &n->id, n->name, &n->qty, &n->price);

    if (findId(root, n->id)) {
        printf("ID already exists!\n");
        free(n);
        return;
    }

    n->next = head;
    head = n;
    root = insert(root, n);

    printf("Item added.\n");
}

// Update Product Stock
void update() {
    int id, q;
    N *n;

    printf("ID and quantity change (+/-): ");
    scanf("%d %d", &id, &q);

    n = findId(root, id);

    if (!n)
        printf("Not found.\n");
    else if (n->qty + q < 0)
        printf("Not enough stock.\n");
    else {
        n->qty += q;
        printf("Updated. New qty: %d\n", n->qty);
    }
}

// Delete Product
void removeItem() {
    int id;
    N *c, *prev = NULL;

    printf("ID to delete: ");
    scanf("%d", &id);

    if (!findId(root, id)) {
        printf("Not found.\n");
        return;
    }

    root = removeT(root, id);

    for (c = head; c->id != id;
         prev = c, c = c->next);

    if (prev) prev->next = c->next;
    else head = c->next;

    free(c);
    printf("Deleted.\n");
}

// Check Low Stock
void lowStock() {
    int lim, f = 0;
    N *c;

    printf("Low stock limit: ");
    scanf("%d", &lim);

    for (c = head; c; c = c->next) {
        if (c->qty <= lim) {
            show(c);
            f = 1;
        }
    }

    if (!f) printf("No low stock items.\n");
}

// Calculate Total Stock Value
void total() {
    int cnt = 0;
    float v = 0;
    N *c;

    for (c = head; c; c = c->next) {
        cnt++;
        v += c->qty * c->price;
    }

    printf("Items: %d, Total value: %.2f\n", cnt, v);
}

// Main Function
int main() {
    int ch, id;
    char s[30];
    N *n;

    while (1) {
        printf("\n==================================\n");
        printf(" WAREHOUSE STOCK MANAGEMENT SYSTEM\n");
        printf("==================================\n");

        printf("1. Add New Product\n");
        printf("2. Display All Products\n");
        printf("3. Search Product By ID\n");
        printf("4. Search Product By Name\n");
        printf("5. Update Stock\n");
        printf("6. Delete Product\n");
        printf("7. Low Stock Alert\n");
        printf("8. Total Stock Value\n");
        printf("9. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &ch) != 1) break;

        switch (ch) {
            case 1:
                add();
                break;

            case 2:
                for (n = head; n; n = n->next)
                    show(n);
                break;

            case 3:
                printf("ID: ");
                scanf("%d", &id);
                n = findId(root, id);
                if (n) show(n);
                else printf("Not found.\n");
                break;

            case 4:
                printf("Name: ");
                scanf("%29s", s);
                n = findName(s);
                if (n) show(n);
                else printf("Not found.\n");
                break;

            case 5:
                update();
                break;

            case 6:
                removeItem();
                break;

            case 7:
                lowStock();
                break;

            case 8:
                total();
                break;

            case 9:
                printf("Thank you!\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

