#include "../common.c"
#include <stdint.h>
#include <stdio.h>

#define MAXLEN 1000

int main() {
        printf("Start\n");
        char line[100];
        Point points[MAXLEN];
        int num = 0;
        for (; fgets(line, sizeof(line), stdin) != NULL; num++) {
                sscanf(line, "%ld,%ld\n", &points[num].x, &points[num].y);
        }

        int64_t max = 0;
        for (int i = 0; i < num; i++) {
                for (int j = i + 1; j < num; j++) {
                        Rect rect = rect_from_points(points[i], points[j]);
                        rect.hx++;
                        rect.hy++;
                        int64_t area = rect_area(rect);
                        max = area > max ? area : max;
                }
        }
        printf("%ld\n", max);
}
