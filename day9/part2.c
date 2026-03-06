#include "../common.c"
#include <stdint.h>
#include <stdio.h>

#define MAXLEN 1000

int main() {
        printf("Start\n");
        char buf[100];
        Point points[MAXLEN];
        Rect seperators[MAXLEN];
        int num = 0;
        for (; fgets(buf, sizeof(buf), stdin) != NULL; num++) {
                sscanf(buf, "%ld,%ld\n", &points[num].x, &points[num].y);
        }
        for (int i = 0; i < num; i++) {
                seperators[i] = rect_from_points(points[i], points[(i + 1) % num]);
        }

        int64_t max = 0;
        for (int i = 0; i < num; i++) {
                for (int j = i + 1; j < num; j++) {
                        Rect rect = rect_from_points(points[i], points[j]);
                        rect.hx++;
                        rect.hy++;
                        int64_t area = rect_area(rect);
                        rect.hx--;
                        rect.hy--;
                        char blocked = 0;
                        for (int k = 0; !blocked && k < num; k++) {
                                Rect sep = seperators[k];
                                char xinside = sep.lx < rect.hx && sep.hx > rect.lx;
                                char yinside = sep.ly < rect.hy && sep.hy > rect.ly;
                                blocked = xinside && yinside;
                        }
                        if (!blocked && area > max) {
                                max = area;
                        }
                }
        }
        printf("%ld\n", max);
}
