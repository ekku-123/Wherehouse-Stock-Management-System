
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linked List Structure
typedef struct N {
    int id, qty;
    float price;
    char name[50];
    struct N *next;
} N;

// Binary Search Tree Structure
typedef struct T {
    N *p;
    struct T *l, *r;
} T;

N *head = NULL;
T *root = NULL;

// Clear input buffer
void clearInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Safe integer input
int readInt(const char *msg, int *value) {
    printf("%s", msg);

    if (scanf("%d", value) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return 0;
    }

    return 1;
}

// Safe float input
int readFloat(const char *msg, float *value) {
    printf("%s", msg);

    if (scanf("%f", value) != 1) {
        printf("Invalid input!\n");
        clearInput();
        return 0;
    }

    return 1;
}

// Search Product by ID in BST
N *findId(T *t, int id) {
    while (t && t->p->id != id)
        t = (id < t->p->id) ? t->l : t->r;

    return t ? t->p : NULL;
}

// Search Product by Name in Linked List
N *findName(char *s) {
    N *c = head;

    while (c) {
        if (strcmp(c->name, s) == 0)
            return c;

        c = c->next;
    }

    return NULL;
}

// Insert Product into BST
T *insert(T *t, N *n) {
    if (!t) {
        t = malloc(sizeof(T));

        if (!t) {
            printf("Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }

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

// Display Product
void show(N *n) {
    printf("ID: %d | Name: %s | Qty: %d | Price: %.2f\n",
           n->id, n->name, n->qty, n->price);
}

// Inorder Traversal (Sorted Display)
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

    if (!n) {
        printf("Memory allocation failed!\n");
        return;
    }

    if (!readInt("Enter Product ID: ", &n->id)) {
        free(n);
        return;
    }

    if (findId(root, n->id)) {
        printf("Product ID already exists!\n");
        free(n);
        return;
    }

    clearInput();

    printf("Enter Product Name: ");

    if (!fgets(n->name, sizeof(n->name), stdin)) {
        free(n);
        return;
    }

    n->name[strcspn(n->name, "\n")] = '\0';

    if (strlen(n->name) == 0) {
        printf("Product name cannot be empty!\n");
        free(n);
        return;
    }

    if (!readInt("Enter Quantity: ", &n->qty)) {
        free(n);
        return;
    }

    if (n->qty < 0) {
        printf("Quantity cannot be negative!\n");
        free(n);
        return;
    }

    if (!readFloat("Enter Price: ", &n->price)) {
        free(n);
        return;
    }

    if (n->price < 0) {
        printf("Price cannot be negative!\n");
        free(n);
        return;
    }

    // Insert into Linked List
    n->next = head;
    head = n;

    // Insert into BST
    root = insert(root, n);

    printf("Product added successfully!\n");
}

// Update Stock
void update() {
    int id, q;
    N *n;

    if (!readInt("Enter Product ID: ", &id))
        return;

    if (!readInt("Enter quantity change (+/-): ", &q))
        return;

    n = findId(root, id);

    if (!n) {
        printf("Product not found!\n");
        return;
    }

    if ((long long)n->qty + q < 0) {
        printf("Not enough stock!\n");
        return;
    }

    if ((long long)n->qty + q > 2147483647LL) {
        printf("Quantity limit exceeded!\n");
        return;
    }

    n->qty += q;

    printf("Stock updated! New quantity: %d\n", n->qty);
}

// Delete Node from BST
T *removeT(T *t, int id) {
    T *c;

    if (!t)
        return NULL;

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

        while (c->l)
            c = c->l;

        t->p = c->p;
        t->r = removeT(t->r, c->p->id);
    }

    return t;
}

// Delete Product
void removeItem() {
    int id;
    N *c, *prev = NULL;

    if (!readInt("Enter Product ID to delete: ", &id))
        return;

    if (!findId(root, id)) {
        printf("Product not found!\n");
        return;
    }

    // Remove from BST
    root = removeT(root, id);

    // Remove from Linked List
    c = head;

    while (c && c->id != id) {
        prev = c;
        c = c->next;
    }

    if (prev)
        prev->next = c->next;
    else
        head = c->next;

    free(c);

    printf("Product deleted successfully!\n");
}

// Low Stock Alert
void lowStock() {
    int lim, f = 0;
    N *c;

    if (!readInt("Enter low stock limit: ", &lim))
        return;

    if (lim < 0) {
        printf("Limit cannot be negative!\n");
        return;
    }

    for (c = head; c; c = c->next) {
        if (c->qty <= lim) {
            show(c);
            f = 1;
        }
    }

    if (!f)
        printf("No low stock items!\n");
}

// Calculate Total Stock Value
void total() {
    int cnt = 0;
    double v = 0;
    N *c;

    for (c = head; c; c = c->next) {
        cnt++;
        v += (double)c->qty * c->price;
    }

    printf("Total Products: %d\n", cnt);
    printf("Total Stock Value: %.2f\n", v);
}

// Free all memory
void cleanup() {
    N *c;
    T *stack[10000];
    int top = 0;

    if (root)
        stack[top++] = root;

    while (top > 0) {
        T *t = stack[--top];

        if (t->l)
            stack[top++] = t->l;

        if (t->r)
            stack[top++] = t->r;

        free(t);
    }

    c = head;

    while (c) {
        N *temp = c;
        c = c->next;
        free(temp);
    }

    root = NULL;
    head = NULL;
}

// Main Function
int main() {
    int ch;
    char s[50];
    N *n;

    while (1) {
        printf("\n====================================\n");
        printf("   WAREHOUSE STOCK MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add New Product\n");
        printf("2. Display All Products (Sorted)\n");
        printf("3. Search Product By ID\n");
        printf("4. Search Product By Name\n");
        printf("5. Update Stock\n");
        printf("6. Delete Product\n");
        printf("7. Low Stock Alert\n");
        printf("8. Total Stock Value\n");
        printf("9. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &ch) != 1) {
            printf("Invalid choice! Enter a number.\n");
            clearInput();
            continue;
        }

        switch (ch) {
            case 1:
                add();
                break;

            case 2:
                if (root)
                    inorder(root);
                else
                    printf("No products available!\n");
                break;

            case 3:
                if (!readInt("Enter Product ID: ", &ch))
                    break;

                n = findId(root, ch);

                if (n)
                    show(n);
                else
                    printf("Product not found!\n");
                break;

            case 4:
                clearInput();
                printf("Enter Product Name: ");

                if (!fgets(s, sizeof(s), stdin))
                    break;

                s[strcspn(s, "\n")] = '\0';

                n = findName(s);

                if (n)
                    show(n);
                else
                    printf("Product not found!\n");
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
                cleanup();
                printf("Thank you for using the system!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
