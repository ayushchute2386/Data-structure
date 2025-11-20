#include <stdio.h>
#include <ctype.h>

#define MAX 100

int values[MAX], topVal = -1;
char ops[MAX];
int topOp = -1;

void pushVal(int x) {
    values[++topVal] = x;
}

int popVal() {
    return values[topVal--];
}

void pushOp(char c) {
    ops[++topOp] = c;
}

char popOp() {
    return ops[topOp--];
}

int prec(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/' || c == '%') return 2;
    return 0;
}

int apply(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return a / b;
    if (op == '%') return a % b;
    return 0;
}

int evaluate(char exp[]) {
    int i = 0, num;

    while (exp[i] != '\0') {
        if (exp[i] == ' ') {
            i++;
            continue;
        }

        if (isdigit(exp[i])) {
            num = 0;
            while (isdigit(exp[i])) {
                num = num * 10 + (exp[i] - '0');
                i++;
            }
            pushVal(num);
            continue;
        }

        if (exp[i] == '(') {
            pushOp(exp[i]);
        }
        else if (exp[i] == ')') {
            while (topOp != -1 && ops[topOp] != '(') {
                int b = popVal();
                int a = popVal();
                char op = popOp();
                pushVal(apply(a, b, op));
            }
            popOp();
        }
        else {
            while (topOp != -1 && prec(ops[topOp]) >= prec(exp[i])) {
                int b = popVal();
                int a = popVal();
                char op = popOp();
                pushVal(apply(a, b, op));
            }
            pushOp(exp[i]);
        }
        i++;
    }

    while (topOp != -1) {
        int b = popVal();
        int a = popVal();
        char op = popOp();
        pushVal(apply(a, b, op));
    }

    return popVal();
}

int main() {
    char exp[MAX];
    fgets(exp, MAX, stdin);
    printf("%d\n", evaluate(exp));
    return 0;
}
