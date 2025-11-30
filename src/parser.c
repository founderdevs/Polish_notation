#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

int parse_expression(const char *expr, Token *output) {
    Stack op_stack;
    init_stack(&op_stack);
    int out_pos = 0;
    int i = 0;
    int len = strlen(expr);
    int success = 1;

    while (i < len && success) {
        if (isspace(expr[i])) {
            i++;
            continue;
        }

        if (isdigit(expr[i]) || expr[i] == '.') {
            char num_str[20] = {0};
            int j = 0;
            while (i < len && (isdigit(expr[i]) || expr[i] == '.')) {
                num_str[j++] = expr[i++];
            }
            output[out_pos++] = (Token){NUM, atof(num_str), ""};
            continue;
        }

        if (expr[i] == 'x') {
            output[out_pos++] = (Token){VAR, 0, ""};
            i++;
            continue;
        }

        int func_len = is_function(expr, i);
        if (func_len > 0) {
            Token t = {FUN, 0, ""};
            strncpy(t.func, expr + i, func_len);
            push(&op_stack, t);
            i += func_len;
            continue;
        }

        if (expr[i] == '(') {
            push(&op_stack, (Token){LP, 0, ""});
            i++;
            continue;
        }

        if (expr[i] == ')') {
            while (!is_empty(&op_stack) && op_stack.data[op_stack.top].type != LP) {
                output[out_pos++] = pop(&op_stack);
            }
            if (is_empty(&op_stack)) {
                success = 0;
            } else {
                pop(&op_stack);
            }
            i++;
            continue;
        }

        if (is_operator(expr[i])) {
            while (!is_empty(&op_stack) && op_stack.data[op_stack.top].type != LP &&
                   precedence(op_stack.data[op_stack.top].func[0]) >= precedence(expr[i])) {
                output[out_pos++] = pop(&op_stack);
            }
            Token t = {OP, 0, {expr[i]}};
            push(&op_stack, t);
            i++;
            continue;
        }

        success = 0;
    }

    while (!is_empty(&op_stack) && success) {
        if (op_stack.data[op_stack.top].type == LP) {
            success = 0;
        } else {
            output[out_pos++] = pop(&op_stack);
        }
    }

    return success ? out_pos : 0;
}
