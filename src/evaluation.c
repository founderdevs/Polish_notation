#include <math.h>
#include <string.h>

#include "graph.h"

double evaluate_rpn(Token *rpn, int count, double x) {
    Stack calc_stack;
    init_stack(&calc_stack);
    double result = NAN;
    int success = 1;

    for (int i = 0; i < count && success; i++) {
        Token t = rpn[i];

        if (t.type == NUM) {
            push(&calc_stack, t);
        } else if (t.type == VAR) {
            push(&calc_stack, (Token){NUM, x, ""});
        } else if (t.type == OP) {
            if (calc_stack.top < 1) {
                success = 0;
            } else {
                double b = pop(&calc_stack).value;
                double a = pop(&calc_stack).value;
                double op_result = 0;

                switch (t.func[0]) {
                    case '+':
                        op_result = a + b;
                        break;
                    case '-':
                        op_result = a - b;
                        break;
                    case '*':
                        op_result = a * b;
                        break;
                    case '/':
                        if (b == 0) {
                            success = 0;
                        } else {
                            op_result = a / b;
                        }
                        break;
                    case '^':
                        op_result = pow(a, b);
                        break;
                    default:
                        success = 0;
                        break;
                }
                if (success) {
                    push(&calc_stack, (Token){NUM, op_result, ""});
                }
            }
        } else if (t.type == FUN) {
            if (is_empty(&calc_stack)) {
                success = 0;
            } else {
                double arg = pop(&calc_stack).value;
                double func_result = 0;

                if (strcmp(t.func, "sin") == 0) {
                    func_result = sin(arg);
                } else if (strcmp(t.func, "cos") == 0) {
                    func_result = cos(arg);
                } else if (strcmp(t.func, "tan") == 0) {
                    func_result = tan(arg);
                } else if (strcmp(t.func, "sqrt") == 0) {
                    if (arg >= 0) {
                        func_result = sqrt(arg);
                    } else {
                        success = 0;
                    }
                } else if (strcmp(t.func, "ln") == 0) {
                    if (arg > 0) {
                        func_result = log(arg);
                    } else {
                        success = 0;
                    }
                } else {
                    success = 0;
                }

                if (success) {
                    push(&calc_stack, (Token){NUM, func_result, ""});
                }
            }
        }
    }

    if (success && !is_empty(&calc_stack)) {
        result = pop(&calc_stack).value;
        if (!is_empty(&calc_stack)) {
            result = NAN;
        }
    }

    return result;
}
