#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common.c"

#define MAXLEN 1000

int main() {
        printf("Start\n");
        char buf[10000];
        int64_t nums[MAXLEN][MAXLEN];
        int64_t res = 0;
        int row = 0;
        while (fgets(buf, sizeof buf, stdin) != NULL) {
                int col = 0;
                for (char *s = strtok(buf, " "); s != NULL; s = strtok(NULL, " ")) {
                        if (s[0] == '*') {
                                int64_t prod = 1;
                                for (int i = 0; i < row; i++) {
                                        prod *= nums[i][col];
                                }
                                res += prod;
                        } else if (s[0] == '+') {
                                int64_t sum = 0;
                                for (int i = 0; i < row; i++) {
                                        sum += nums[i][col];
                                }
                                res += sum;
                        } else {
                                sscanf(s, "%lld", &nums[row][col]);
                        }
                        col++;
                }
                row++;
        }

        printf("%lld\n", res);
}
