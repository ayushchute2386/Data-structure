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

int findMin(struct Node* root) {
    if (!root) return -1;
    while (root->left) root = root->left;
    return root->data;
}

int findMax(struct Node* root) {
    if (!root) return -1;
    while (root->right) root = root->right;
    return root->data;
}

int main() {
    struct Node* root = NULL;
    int a[] = {40, 20, 60, 10, 30, 50, 70};
    for (int i = 0; i < 7; i++) root = insert(root, a[i]);

    printf("Min: %d\n", findMin(root));
    printf("Max: %d\n", findMax(root));

    return 0;
}
