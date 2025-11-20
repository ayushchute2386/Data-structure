#include <stdio.h>

#define MAX 50

int arr[MAX];
int front1 = -1, rear1 = -1;
int front2 = MAX, rear2 = MAX;


void enqueue1(int value) {
    if (rear1 + 1 == rear2) {
        printf("Overflow! No space to insert %d in Queue 1\n", value);
        return;
    }

    if (front1 == -1)
        front1 = 0;

    rear1++;
    arr[rear1] = value;
    printf("%d added to Queue 1\n", value);
}


void enqueue2(int value) {
    if (rear2 - 1 == rear1) {
        printf("Overflow! No space to insert %d in Queue 2\n", value);
        return;
    }

    if (front2 == MAX)
        front2 = MAX - 1;

    rear2--;
    arr[rear2] = value;
    printf("%d added to Queue 2\n", value);
}


void dequeue1() {
    if (front1 == -1 || front1 > rear1) {
        printf("Underflow! Queue 1 is empty\n");
        front1 = rear1 = -1;
        return;
    }

    printf("%d removed from Queue 1\n", arr[front1]);
    front1++;
}


void dequeue2() {
    if (front2 == MAX || front2 < rear2) {
        printf("Underflow! Queue 2 is empty\n");
        front2 = rear2 = MAX;
        return;
    }

    printf("%d removed from Queue 2\n", arr[front2]);
    front2--;
}

void display1() {
    if (front1 == -1 || front1 > rear1) {
        printf("Queue 1 is empty\n");
        return;
    }

    printf("Queue 1: ");
    for (int i = front1; i <= rear1; i++)
        printf("%d ", arr[i]);
    printf("\n");
}


void display2() {
    if (front2 == MAX || front2 < rear2) {
        printf("Queue 2 is empty\n");
        return;
    }

    printf("Queue 2: ");
    for (int i = front2; i >= rear2; i--)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Two Queues Using One Array ---\n");
        printf("1. Enqueue Queue 1\n2. Enqueue Queue 2\n");
        printf("3. Dequeue Queue 1\n4. Dequeue Queue 2\n");
        printf("5. Display Queue 1\n6. Display Queue 2\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueue1(value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                enqueue2(value);
                break;

            case 3:
                dequeue1();
                break;

            case 4:
                dequeue2();
                break;

            case 5:
                display1();
                break;

            case 6:
                display2();
                break;

            case 7:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
