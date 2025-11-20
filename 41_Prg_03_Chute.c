#include <stdio.h>

#define MAX 50

int arr[MAX];
int top1 = -1;
int top2 = MAX;


void push1(int value) {
    if (top1 + 1 == top2) {
        printf("Overflow! No space to push %d\n", value);
        return;
    }
    arr[++top1] = value;
    printf("%d pushed to Stack 1\n", value);
}


void push2(int value) {
    if (top2 - 1 == top1) {
        printf("Overflow! No space to push %d\n", value);
        return;
    }
    arr[--top2] = value;
    printf("%d pushed to Stack 2\n", value);
}


void pop1() {
    if (top1 == -1) {
        printf("Underflow in Stack 1\n");
        return;
    }
    printf("%d popped from Stack 1\n", arr[top1--]);
}


void pop2() {
    if (top2 == MAX) {
        printf("Underflow in Stack 2\n");
        return;
    }
    printf("%d popped from Stack 2\n", arr[top2++]);
}


void display() {
    int i;

    printf("\nStack 1: ");
    if (top1 == -1)
        printf("Empty");
    else
        for (i = top1; i >= 0; i--)
            printf("%d ", arr[i]);

    printf("\nStack 2: ");
    if (top2 == MAX)
        printf("Empty");
    else
        for (i = top2; i < MAX; i++)
            printf("%d ", arr[i]);

    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Two Stacks Using One Array ---\n");
        printf("1. Push Stack 1\n2. Push Stack 2\n");
        printf("3. Pop Stack 1\n4. Pop Stack 2\n");
        printf("5. Display\n6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                push1(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                push2(value);
                break;

            case 3:
                pop1();
                break;

            case 4:
                pop2();
                break;

            case 5:
                display();
                break;

            case 6:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
