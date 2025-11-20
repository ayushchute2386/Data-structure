#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* create(int x) {
    struct Node* t = malloc(sizeof(struct Node));
    t->data = x;
    t->left = NULL;
    t->right = NULL;
    return t;
}

struct Node* insert(struct Node* root, int x) {
    if (!root) return create(x);
    if (x < root->data) root->left = insert(root->left, x);
    else if (x > root->data) root->right = insert(root->right, x);
    return root;
}

void inorder(struct Node* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node* root) {
    if (!root) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

void bfs(struct Node* root) {
    if (!root) return;
    struct Node* q[100];
    int f = 0, r = 0;
    q[r++] = root;
    while (f < r) {
        struct Node* t = q[f++];
        printf("%d ", t->data);
        if (t->left) q[r++] = t->left;
        if (t->right) q[r++] = t->right;
    }
}

void dfs(struct Node* root) {
    if (!root) return;
    struct Node* st[100];
    int top = -1;
    st[++top] = root;
    while (top >= 0) {
        struct Node* t = st[top--];
        printf("%d ", t->data);
        if (t->right) st[++top] = t->right;
        if (t->left) st[++top] = t->left;
    }
}

struct Node* mirror(struct Node* root) {
    if (!root) return NULL;
    struct Node* l = mirror(root->left);
    struct Node* r = mirror(root->right);
    root->left = r;
    root->right = l;
    return root;
}

struct Node* find(struct Node* root, int x) {
    if (!root) return NULL;
    if (root->data == x) return root;
    if (x < root->data) return find(root->left, x);
    return find(root->right, x);
}

struct Node* findParent(struct Node* root, int x) {
    if (!root || root->data == x) return NULL;
    if ((root->left && root->left->data == x) ||
        (root->right && root->right->data == x))
        return root;
    if (x < root->data) return findParent(root->left, x);
    return findParent(root->right, x);
}

struct Node* findGrandParent(struct Node* root, int x) {
    struct Node* p = findParent(root, x);
    if (!p) return NULL;
    return findParent(root, p->data);
}

struct Node* findUncle(struct Node* root, int x) {
    struct Node* gp = findGrandParent(root, x);
    if (!gp) return NULL;
    struct Node* p = findParent(root, x);
    if (gp->left == p) return gp->right;
    return gp->left;
}

void printChildren(struct Node* root, int x) {
    struct Node* t = find(root, x);
    if (!t) return;
    if (t->left) printf("%d ", t->left->data);
    if (t->right) printf("%d ", t->right->data);
}

void printSibling(struct Node* root, int x) {
    struct Node* p = findParent(root, x);
    if (!p) return;
    if (p->left && p->left->data != x) printf("%d ", p->left->data);
    else if (p->right && p->right->data != x) printf("%d ", p->right->data);
}

int main() {
    struct Node* root = NULL;
    int a[] = {40, 20, 60, 10, 30, 50, 70};
    for (int i = 0; i < 7; i++) root = insert(root, a[i]);

    printf("Inorder: ");
    inorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nBFS: ");
    bfs(root);

    printf("\nDFS: ");
    dfs(root);

    printf("\nChildren(20): ");
    printChildren(root, 20);

    printf("\nSibling(30): ");
    printSibling(root, 30);

    struct Node* p = findParent(root, 50);
    if (p) printf("\nParent(50): %d", p->data);

    struct Node* gp = findGrandParent(root, 50);
    if (gp) printf("\nGrandparent(50): %d", gp->data);

    struct Node* u = findUncle(root, 50);
    if (u) printf("\nUncle(50): %d", u->data);

    printf("\nMirror Inorder: ");
    mirror(root);
    inorder(root);

    return 0;
}
