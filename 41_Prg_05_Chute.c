#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *a;
    int top, n;
} Stack;

Stack* create(int n) {
    Stack *s = malloc(sizeof(Stack));
    s->a = malloc(n);
    s->top = -1;
    s->n = n;
    return s;
}

void push(Stack *s, char c) {
    s->a[++s->top] = c;
}

char pop(Stack *s) {
    return s->a[s->top--];
}

int match(char o, char c) {
    return (o=='('&&c==')')||(o=='{'&&c=='}')||(o=='['&&c==']');
}

int main() {
    char exp[200];
    scanf("%s", exp);
    int len = strlen(exp);
    Stack *s = create(len);

    for (int i = 0; i < len; i++) {
        char c = exp[i];
        if (c=='('||c=='{'||c=='[') push(s, c);
        else if (c==')'||c=='}'||c==']') {
            if (s->top==-1 || !match(pop(s), c)) {
                printf("Not Balanced");
                return 0;
            }
        }
    }

    if (s->top==-1) printf("Balanced");
    else printf("Not Balanced");
    return 0;
}
