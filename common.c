#include <stdint.h>

typedef int64_t i64;

i64 i64abs(i64 value) { return value < 0 ? -value : value; }
i64 i64min(i64 a, i64 b) { return a < b ? a : b; }
i64 i64max(i64 a, i64 b) { return a > b ? a : b; }

int abs_int(int value) { return value < 0 ? -value : value; }

i64 log10_int64(i64 value) {
        i64 log = 0;
        while (value) {
                log++;
                value /= 10;
        }
        return log;
}

i64 pow_int64(i64 base, i64 power) {
        i64 value = 1;
        for (i64 i = 0; i < power; i++) {
                value *= base;
        }
        return value;
}

typedef struct {
        i64 x, y;
} Point;

typedef struct {
        Point a, b;
} Line;

typedef struct {
        i64 lx, hx, ly, hy;
} Rect;

Rect rect_from_points(Point a, Point b) {
        return (Rect){.lx = i64min(a.x, b.x),
                      .hx = i64max(a.x, b.x),
                      .ly = i64min(a.y, b.y),
                      .hy = i64max(a.y, b.y)};
}

i64 rect_area(Rect rect) { return (rect.hx - rect.lx) * (rect.hy - rect.ly); }
