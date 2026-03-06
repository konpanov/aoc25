#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common.c"

#define MAXLEN 10000

int main() {
        printf("Start\n");
        char buf[MAXLEN];
        char digits[10][MAXLEN];
        int64_t res = 0;
        int num = 0;
        int row = 0;
        int col = 0;
        char input;
        while (input = fgetc(stdin), input != EOF) {
                if (input == '\n') {
                        row++;
                        col = 0;
                } else {
                        digits[row][col] = input;
                        col++;
                        num++;
                }
        }
        col = num / row;

        int64_t solution = 0;
        char op;
        for (int j = 0; j < col; j++) {
                if (digits[row - 1][j] != ' ') {
                        op = digits[row - 1][j];
                        solution = op == '*' ? 1 : 0;
                }

                int empty = 1;
                int64_t number = 0;
                for (int i = 0; i < row - 1; i++) {
                        if (digits[i][j] != ' ') {
                                empty = 0;
                                number *= 10;
                                number += digits[i][j] - '0';
                        }
                }
                if (!empty) {
                        solution = op == '*' ? solution * number : solution + number;
                }

                if (empty || j + 1 == col) {
			res += solution;
                }
        }

        printf("%lld\n", res);
}
