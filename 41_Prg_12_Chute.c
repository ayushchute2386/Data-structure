#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int x) {
    struct Node* t = malloc(sizeof(struct Node));
    t->data = x;
    t->next = NULL;
    return t;
}

void append(struct Node** head, int x) {
    struct Node* t = createNode(x);
    if (!*head) {
        *head = t;
        return;
    }
    struct Node* p = *head;
    while (p->next) p = p->next;
    p->next = t;
}

void insertAtBeg(struct Node** head, int x) {
    struct Node* t = createNode(x);
    t->next = *head;
    *head = t;
}

void insertAtPos(struct Node** head, int pos, int x) {
    if (pos == 1) {
        insertAtBeg(head, x);
        return;
    }
    struct Node* p = *head;
    for (int i = 1; i < pos - 1 && p; i++) p = p->next;
    if (!p) return;
    struct Node* t = createNode(x);
    t->next = p->next;
    p->next = t;
}

void deleteAtPos(struct Node** head, int pos) {
    if (!*head) return;
    struct Node* temp;
    if (pos == 1) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
        return;
    }
    struct Node* p = *head;
    for (int i = 1; i < pos - 1 && p; i++) p = p->next;
    if (!p || !p->next) return;
    temp = p->next;
    p->next = temp->next;
    free(temp);
}

void reverse(struct Node** head) {
    struct Node *prev = NULL, *curr = *head, *next;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    *head = prev;
}

struct Node* merge(struct Node* a, struct Node* b) {
    if (!a) return b;
    if (!b) return a;
    struct Node* head = NULL;
    struct Node* tail = NULL;
    while (a && b) {
        struct Node* t;
        if (a->data < b->data) {
            t = a;
            a = a->next;
        } else {
            t = b;
            b = b->next;
        }
        if (!head) {
            head = tail = t;
        } else {
            tail->next = t;
            tail = t;
        }
    }
    tail->next = a ? a : b;
    return head;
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
    struct Node *p, *l = NULL;
    while (swapped) {
        swapped = 0;
        p = *head;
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
    insertAtBeg(&head, 7);
    insertAtPos(&head, 3, 4);
    deleteAtPos(&head, 2);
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
