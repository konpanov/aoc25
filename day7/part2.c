#include <stdio.h>
#include <string.h>

#include "../common.c"

#define MAXLEN 1000

// 1148909128 is to low

int main() {
        printf("Start\n");
        char buf[1000];
        int64_t beams[MAXLEN];
        int64_t count = 0;
        fgets(buf + 1, (sizeof buf) - 1, stdin);
        for (int i = 1; buf[i] != '\n'; i++) {
                if (buf[i] == 'S') {
                        beams[i] = 1;
                }
        }
        while (fgets(buf + 1, (sizeof buf) - (sizeof buf[0]), stdin) != NULL) {
                int64_t new_beams[MAXLEN];
                count = 0;
                for (int i = 1; buf[i] != '\n'; i++) {
                        new_beams[i] = 0;
                }
                for (int i = 1; buf[i] != '\n'; i++) {
                        if (buf[i] != '^') {
                                new_beams[i] += beams[i];
                                continue;
                        }
                        new_beams[i - 1] += beams[i];
                        new_beams[i + 1] += beams[i];
                        new_beams[i] = 0;
                }
                for (int i = 1; buf[i] != '\n'; i++) {
                        beams[i] = new_beams[i];
                        count += beams[i];
                        printf("%ld ", beams[i]);
                }
                printf("\n");
        }
        printf("%ld\n", count);
}
