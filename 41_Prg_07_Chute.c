#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch) {
    if (top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = ch;
}


char pop() {
    if (top == -1)
        return '\0';
    return stack[top--];
}


char peek() {
    if (top == -1)
        return '\0';
    return stack[top];
}


int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/':
        case '%': return 2;
        case '+':
        case '-': return 1;
        default: return 0;
    }
}


void infixToPostfix(char infix[], char postfix[]) {
    int i = 0, j = 0;
    char ch;

    while ((ch = infix[i++]) != '\0') {

        
        if (isalnum(ch)) {
            postfix[j++] = ch;
        }

       
        else if (ch == '(') {
            push(ch);
        }

        
        else if (ch == ')') {
            while (top != -1 && peek() != '(')
                postfix[j++] = pop();
            pop();  
        }

        
        else {
            while (top != -1 && precedence(peek()) >= precedence(ch)) {
                postfix[j++] = pop();
            }
            push(ch);
        }
    }

    
    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}
