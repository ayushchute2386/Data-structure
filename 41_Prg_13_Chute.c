#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* newNode(int x) {
    struct Node* t = malloc(sizeof(struct Node));
    t->data = x;
    t->prev = NULL;
    t->next = NULL;
    return t;
}

void append(struct Node** head, int x) {
    struct Node* t = newNode(x);
    if (!*head) {
        *head = t;
        return;
    }
    struct Node* p = *head;
    while (p->next) p = p->next;
    p->next = t;
    t->prev = p;
}

void insertBeg(struct Node** head, int x) {
    struct Node* t = newNode(x);
    t->next = *head;
    if (*head) (*head)->prev = t;
    *head = t;
}

void insertPos(struct Node** head, int pos, int x) {
    if (pos == 1) {
        insertBeg(head, x);
        return;
    }
    struct Node* p = *head;
    for (int i = 1; i < pos - 1 && p; i++) p = p->next;
    if (!p) return;
    struct Node* t = newNode(x);
    t->next = p->next;
    if (p->next) p->next->prev = t;
    p->next = t;
    t->prev = p;
}

void deletePos(struct Node** head, int pos) {
    if (!*head) return;
    struct Node* p = *head;
    if (pos == 1) {
        *head = p->next;
        if (*head) (*head)->prev = NULL;
        free(p);
        return;
    }
    for (int i = 1; i < pos && p; i++) p = p->next;
    if (!p) return;
    if (p->prev) p->prev->next = p->next;
    if (p->next) p->next->prev = p->prev;
    free(p);
}

void reverse(struct Node** head) {
    struct Node *t = NULL, *p = *head;
    while (p) {
        t = p->prev;
        p->prev = p->next;
        p->next = t;
        p = p->prev;
    }
    if (t) *head = t->prev;
}

struct Node* merge(struct Node* a, struct Node* b) {
    if (!a) return b;
    if (!b) return a;
    struct Node* h = NULL;
    struct Node* t = NULL;
    while (a && b) {
        struct Node* x;
        if (a->data < b->data) {
            x = a;
            a = a->next;
        } else {
            x = b;
            b = b->next;
        }
        x->prev = x->next = NULL;
        if (!h) {
            h = t = x;
        } else {
            t->next = x;
            x->prev = t;
            t = x;
        }
    }
    struct Node* r = a ? a : b;
    while (r) {
        struct Node* x = r;
        r = r->next;
        x->prev = x->next = NULL;
        t->next = x;
        x->prev = t;
        t = x;
    }
    return h;
}

struct Node* findMiddle(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

void sortList(struct Node** head) {
    if (!*head) return;
    int swapped = 1;
    struct Node* l = NULL;
    while (swapped) {
        swapped = 0;
        struct Node* p = *head;
        while (p->next != l) {
            if (p->data > p->next->data) {
                int t = p->data;
                p->data = p->next->data;
                p->next->data = t;
                swapped = 1;
            }
            p = p->next;
        }
        l = p;
    }
}

int detectLoop(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }
    return 0;
}

int sumList(struct Node* head) {
    int s = 0;
    while (head) {
        s += head->data;
        head = head->next;
    }
    return s;
}

void printOddEven(struct Node* head) {
    struct Node* p = head;
    while (p) {
        if (p->data % 2 != 0) printf("%d ", p->data);
        p = p->next;
    }
    p = head;
    while (p) {
        if (p->data % 2 == 0) printf("%d ", p->data);
        p = p->next;
    }
}

void display(struct Node* head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
}

int main() {
    struct Node* head = NULL;
    append(&head, 5);
    append(&head, 2);
    append(&head, 9);
    append(&head, 1);
    insertBeg(&head, 7);
    insertPos(&head, 3, 4);
    deletePos(&head, 2);
    reverse(&head);
    sortList(&head);
    printf("List: ");
    display(head);
    struct Node* mid = findMiddle(head);
    printf("\nMiddle: %d", mid->data);
    printf("\nSum: %d", sumList(head));
    printf("\nOdd-Even: ");
    printOddEven(head);
    return 0;
}
