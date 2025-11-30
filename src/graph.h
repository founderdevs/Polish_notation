#ifndef GRAPH_H
#define GRAPH_H

#define W 80
#define H 25
#define PI 3.141592653589793
#define MAX_EXPR 100

typedef enum { NUM, VAR, OP, FUN, LP, RP } TokenType;

typedef struct {
    TokenType type;
    double value;
    char func[5];
} Token;

typedef struct {
    Token data[MAX_EXPR];
    int top;
} Stack;

void init_stack(Stack *s);
int is_empty(Stack *s);
void push(Stack *s, Token t);
Token pop(Stack *s);
int is_operator(char c);
int precedence(char op);
int is_function(const char *expr, int pos);
int validate_expression(const char *expr);
int parse_expression(const char *expr, Token *output);
double evaluate_rpn(Token *rpn, int count, double x);
void plot_function(const char *expr);

#endif
