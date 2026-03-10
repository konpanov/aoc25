#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common.c"

#define MAXLEN 1000

struct pair {
        int a;
        int b;
        int64_t d;
};

int64_t distance(int64_t *a, int64_t *b) {
        int64_t p1 = a[0] - b[0];
        int64_t p2 = a[1] - b[1];
        int64_t p3 = a[2] - b[2];
        return p1 * p1 + p2 * p2 + p3 * p3;
}
int cmp_int(const void *a, const void *b) {
        int *pa = (int *)a;
        int *pb = (int *)b;
        if (*pa < *pb)
                return 1;
        if (*pa > *pb)
                return -1;
        return 0;
}
int cmp_pairs(const void *a, const void *b) {
        struct pair *pa = (struct pair *)a;
        struct pair *pb = (struct pair *)b;
        if (pa->d < pb->d)
                return -1;
        if (pa->d > pb->d)
                return 1;
        return 0;
}

int main() {
        printf("Start\n");
        int connection_budget = 1000;
        char buf[20];
        int64_t P[MAXLEN][3];
        int num = 0;
        while (fgets(buf, sizeof buf, stdin) != NULL) {
                sscanf(buf, "%ld,%ld,%ld\n", &P[num][0], &P[num][1], &P[num][2]);
                num++;
        }
        int circet[num];
        int count[num];
        struct pair *pairs =
            (struct pair *)malloc(sizeof(struct pair) * num * num / 2);
        int pair_num = 0;
        for (int i = 0; i < num; i++) {
                for (int j = i + 1; j < num; j++) {
                        pairs[pair_num].a = i;
                        pairs[pair_num].b = j;
                        pairs[pair_num].d = distance(P[i], P[j]);
                        struct pair p = pairs[pair_num];
                        pair_num++;
                }
        }
        qsort(pairs, pair_num, sizeof(struct pair), cmp_pairs);

        for (int i = 0; i < num; i++) {
                circet[i] = i;
        }
        for (int i = 0; ; i++) {
                struct pair p = pairs[i];
                int ca = circet[p.a];
                int cb = circet[p.b];
                if (ca != cb) {
                        for (int j = 0; j < num; j++) {
                                if (circet[j] == ca) {
                                        circet[j] = cb;
                                }
                        }
                        for (int i = 0; i < num; i++) {
                                count[i] = 0;
                        }
                        for (int i = 0; i < num; i++) {
                                count[circet[i]]++;
                        }
                        for (int i = 0; i < num; i++) {
                                if (count[i] == num) {
                                        printf("%ld\n", P[p.a][0]* P[p.b][0]);
                                        free(pairs);
                                        return 0;
                                }
                        }
                }
        }
}
