#include <ctype.h>
#include <string.h>

#include "graph.h"

int is_operator(char c) { return c == '+' || c == '-' || c == '*' || c == '/' || c == '^'; }

int precedence(char op) {
    int result = 0;
    if (op == '+' || op == '-') {
        result = 1;
    } else if (op == '*' || op == '/') {
        result = 2;
    } else if (op == '^') {
        result = 3;
    }
    return result;
}

int is_function(const char *expr, int pos) {
    int result = 0;
    if (strncmp(expr + pos, "sin", 3) == 0) {
        result = 3;
    } else if (strncmp(expr + pos, "cos", 3) == 0) {
        result = 3;
    } else if (strncmp(expr + pos, "tan", 3) == 0) {
        result = 3;
    } else if (strncmp(expr + pos, "sqrt", 4) == 0) {
        result = 4;
    } else if (strncmp(expr + pos, "ln", 2) == 0) {
        result = 2;
    }
    return result;
}

int validate_expression(const char *expr) {
    int paren = 0;
    int len = strlen(expr);
    int valid = 1;

    if (len == 0) {
        valid = 0;
    } else {
        for (int i = 0; i < len && valid; i++) {
            if (expr[i] == '(') {
                paren++;
            } else if (expr[i] == ')') {
                paren--;
                if (paren < 0) {
                    valid = 0;
                }
            }
            if (!isspace(expr[i]) && !isdigit(expr[i]) && !isalpha(expr[i]) &&
                !strchr("+-*/.^()x", expr[i])) {
                valid = 0;
            }
        }
    }
    return valid && (paren == 0);
}
