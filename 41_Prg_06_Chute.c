#include <stdio.h>

#define MAX 50

int stack[MAX];
int top = -1;


void push(int bit) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = bit;
}


int pop() {
    if (top == -1)
        return -1;    
    return stack[top--];
}

int main() {
    int num, temp;

    printf("Enter a decimal number: ");
    scanf("%d", &num);

    if (num == 0) {
        printf("Binary: 0\n");
        return 0;
    }

    temp = num;

    
    while (temp > 0) {
        push(temp % 2);
        temp /= 2;
    }

    printf("Binary: ");

   
    while (top != -1) {
        printf("%d", pop());
    }

    printf("\n");
    return 0;
}
