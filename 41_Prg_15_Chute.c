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

void printRange(struct Node* root, int low, int high) {
    if (!root) return;
    if (root->data > low) printRange(root->left, low, high);
    if (root->data >= low && root->data <= high) printf("%d ", root->data);
    if (root->data < high) printRange(root->right, low, high);
}

int main() {
    struct Node* root = NULL;
    int a[] = {40, 20, 60, 10, 30, 50, 70};
    for (int i = 0; i < 7; i++) root = insert(root, a[i]);

    int low = 25, high = 55;
    printRange(root, low, high);

    return 0;
}
