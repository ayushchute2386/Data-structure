#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Trie {
    struct Trie* child[26];
    int end;
};

struct Trie* createNode() {
    struct Trie* t = malloc(sizeof(struct Trie));
    t->end = 0;
    for (int i = 0; i < 26; i++) t->child[i] = NULL;
    return t;
}

void insert(struct Trie* root, char* word) {
    struct Trie* p = root;
    for (int i = 0; word[i]; i++) {
        int idx = word[i] - 'a';
        if (!p->child[idx]) p->child[idx] = createNode();
        p = p->child[idx];
    }
    p->end = 1;
}

int search(struct Trie* root, char* word) {
    struct Trie* p = root;
    for (int i = 0; word[i]; i++) {
        int idx = word[i] - 'a';
        if (!p->child[idx]) return 0;
        p = p->child[idx];
    }
    return p->end;
}

int main() {
    struct Trie* root = createNode();

    insert(root, "apple");
    insert(root, "bat");
    insert(root, "ball");

    printf("%d\n", search(root, "apple"));
    printf("%d\n", search(root, "bat"));
    printf("%d\n", search(root, "cat"));

    return 0;
}
