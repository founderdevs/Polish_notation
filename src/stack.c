#include "graph.h"

void init_stack(Stack *s) { s->top = -1; }

int is_empty(Stack *s) { return s->top == -1; }

void push(Stack *s, Token t) {
    if (s->top < MAX_EXPR - 1) {
        s->data[++s->top] = t;
    }
}

Token pop(Stack *s) {
    Token result = {0};
    if (!is_empty(s)) {
        result = s->data[s->top--];
    }
    return result;
}
