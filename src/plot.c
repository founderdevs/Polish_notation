#include <math.h>
#include <stdio.h>

#include "graph.h"

void initialize_grid(char grid[H][W]) {
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            grid[i][j] = '.';
        }
    }
}

void plot_function(const char *expr) {
    if (!validate_expression(expr)) {
        printf("n/a\n");
        return;
    }

    Token rpn[MAX_EXPR];
    int rpn_count = parse_expression(expr, rpn);
    if (rpn_count <= 0) {
        printf("n/a\n");
        return;
    }

    char grid[H][W];
    initialize_grid(grid);
    int origin_y = 12;

    for (int x = 0; x < W; x++) {
        double math_x = (4 * PI * x) / (W - 1);
        double y = evaluate_rpn(rpn, rpn_count, math_x);

        if (!isnan(y) && y >= -1.0 && y <= 1.0) {
            int screen_y = origin_y - (int)round(y * 12);
            if (screen_y >= 0 && screen_y < H) {
                grid[screen_y][x] = '*';
            }
        }
    }

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}
