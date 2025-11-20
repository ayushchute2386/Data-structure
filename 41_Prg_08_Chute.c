#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;


void push(char ch) {
    if (top < MAX - 1)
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


void reverse(char str[]) {
    int n = strlen(str);
    for (int i = 0; i < n/2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}


void infixToPostfix(char infix[], char postfix[]) {
    top = -1;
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
            while (top != -1 && precedence(peek()) >= precedence(ch))
                postfix[j++] = pop();
            push(ch);
        }
    }

    while (top != -1)
        postfix[j++] = pop();

    postfix[j] = '\0';
}

int main() {
    char infix[MAX], reversed[MAX], postfix[MAX], prefix[MAX];

    printf("Enter an infix expression: ");
    fgets(infix, sizeof(infix), stdin);

    infix[strcspn(infix, "\n")] = '\0';  

    strcpy(reversed, infix);

    
    reverse(reversed);

    
    for (int i = 0; reversed[i] != '\0'; i++) {
        if (reversed[i] == '(') reversed[i] = ')';
        else if (reversed[i] == ')') reversed[i] = '(';
    }

    
    infixToPostfix(reversed, postfix);

    
    strcpy(prefix, postfix);
    reverse(prefix);

    printf("Prefix expression: %s\n", prefix);

    return 0;
}
