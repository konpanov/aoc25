#include "../common.c"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXLEN 1000

size_t compress(i64 *real, size_t n, i64 *out) {
        size_t n2 = n * 2;
        i64 comp[n2];
        for (int i = 0; i < n; i++) {
                comp[i] = real[i];
                comp[n + i] = real[i] + 1;
        }
        qsort(comp, n2, sizeof(i64), i64compare);
        size_t xsize = i64set(comp, n2);
        for (int i = 0; i < n; i++) {
                i64 *p = bsearch(&real[i], comp, xsize, sizeof(i64), i64compare);
                out[i] = p - (i64 *)comp + 1;
        }
        xsize += 2;
        return xsize;
}

int main() {
        printf("Start\n");
        char buf[100];
        i64 real_xs[MAXLEN];
        i64 real_ys[MAXLEN];
        size_t num = 0;
        for (; fgets(buf, sizeof(buf), stdin) != NULL; num++) {
                sscanf(buf, "%ld,%ld\n", &real_xs[num], &real_ys[num]);
        }

        i64 comp_xs[MAXLEN];
        i64 comp_ys[MAXLEN];
        size_t xsize = compress(real_xs, num, comp_xs);
        size_t ysize = compress(real_ys, num, comp_ys);

        int grid[xsize][ysize];
        for (int y = 0; y < ysize; y++) {
                for (int x = 0; x < xsize; x++) {
                        grid[x][y] = 1;
                }
        }

        for (int i = 0; i < num; i++) {
                int j = (i + 1) % num;
                i64 lx = i64min(comp_xs[i], comp_xs[j]);
                i64 ly = i64min(comp_ys[i], comp_ys[j]);
                i64 hx = i64max(comp_xs[i], comp_xs[j]);
                i64 hy = i64max(comp_ys[i], comp_ys[j]);
                for (int y = ly; y <= hy; y++) {
                        for (int x = lx; x <= hx; x++) {
                                grid[x][y] = 2;
                        }
                }
        }

        int queue_size = 1;
        Point directions[4] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
        Point queue[xsize * ysize];
        queue[0] = (Point){0, 0};
        for (int i = 0; i < queue_size; i++) {
                Point p = queue[i];
                for (int j = 0; j < 4; j++) {
                        Point target = {queue[i].x + directions[j].x,
                                        queue[i].y + directions[j].y};
                        char empty = grid[target.x][target.y] == 1 &&
                                     0 <= target.x && target.x <= xsize &&
                                     0 <= target.y && target.y <= ysize;
                        if (empty) {
                                grid[target.x][target.y] = 0;
                                queue[queue_size++] = target;
                        }
                }
        }

        i64 prefixsum[xsize][ysize];
        for (int x = 0; x < xsize; x++) {
                for (int y = 0; y < ysize; y++) {
                        prefixsum[x][y] = 0;
                }
        }
        for (int x = 1; x < xsize; x++) {
                for (int y = 1; y < ysize; y++) {
                        prefixsum[x][y] = 0;
                        if (grid[x][y]) {
                                prefixsum[x][y] = 1;
                        }
                        prefixsum[x][y] += prefixsum[x - 1][y];
                        prefixsum[x][y] += prefixsum[x][y - 1];
                        prefixsum[x][y] -= prefixsum[x - 1][y - 1];
                }
        }

        i64 max = 0;
        for (int i = 0; i < num; i++) {
                for (int j = 0; j < num; j++) {
                        Rect r = rect_from_points(
                            (Point){.x = comp_xs[i], .y = comp_ys[i]},
                            (Point){.x = comp_xs[j], .y = comp_ys[j]});
                        i64 expected = rect_area(r);
                        i64 actual = prefixsum[r.hx][r.hy];
                        actual -= prefixsum[r.hx][r.ly];
                        actual -= prefixsum[r.lx][r.hy];
                        actual += prefixsum[r.lx][r.ly];
                        Rect real = rect_from_points(
                            (Point){.x = real_xs[i], .y = real_ys[i]},
                            (Point){.x = real_xs[j], .y = real_ys[j]});
                        real.hx++;
                        real.hy++;
                        i64 area = rect_area(real);
                        if (expected == actual && area > max) {
                                max = area;
                        }
                }
        }
        printf("%ld\n", max);
}
