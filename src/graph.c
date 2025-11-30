#include "graph.h"

#include <stdio.h>
#include <string.h>

int main() {
    char expr[MAX_EXPR];
    int result = 0;

    if (fgets(expr, sizeof(expr), stdin) == NULL) {
        printf("n/a\n");
        result = 1;
    } else {
        expr[strcspn(expr, "\n")] = '\0';
        if (strlen(expr) == 0) {
            printf("n/a\n");
            result = 1;
        } else {
            plot_function(expr);
        }
    }

    return result;
}
