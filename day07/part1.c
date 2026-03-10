#include <stdio.h>
#include <string.h>

#include "../common.c"

#define MAXLEN 1000

int main() {
        printf("Start\n");
        char buf[1000];
        char beams[MAXLEN];
        int count = 0;
        fgets(buf + 1, (sizeof buf) - 1, stdin);
        for (int i = 1; buf[i] != '\n'; i++) {
                if (buf[i] == 'S') {
                        beams[i] = 1;
                }
        }
        while (fgets(buf + 1, (sizeof buf) - (sizeof buf[0]), stdin) != NULL) {
                int col = 1;
                for (int i = 1; buf[i] != '\n'; i++) {
                        if (buf[i] == '^') {
                                if (beams[i] == 1) {
                                        beams[i - 1] = buf[i - 1] == '^' ? 0 : 1;
                                        beams[i + 1] = 1;
                                        count++;
                                }
                                beams[i] = 0;
                        }
                }
        }
        printf("%d\n", count);
}
