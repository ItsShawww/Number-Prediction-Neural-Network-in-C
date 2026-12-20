#include"ui.h"

void paint_radius_255(float grid[GRID_H][GRID_W], float cx, float cy, float radius, float peak_0_255) {
    float peak = peak_0_255 / 255.0f;
    if (peak < 0.0f) peak = 0.0f;
    if (peak > 1.0f) peak = 1.0f;

    int r = (int)ceilf(radius) + 1;
    int x0 = (int)floorf(cx) - r;
    int x1 = (int)floorf(cx) + r;
    int y0 = (int)floorf(cy) - r;
    int y1 = (int)floorf(cy) + r;

    float inv_r = (radius > 0.0f) ? (1.0f / radius) : 1.0f;

    for (int y = y0; y <= y1; y++) {
        if (y < 0 || y >= GRID_H) continue;
        for (int x = x0; x <= x1; x++) {
            if (x < 0 || x >= GRID_W) continue;

            float dx = (x + 0.5f) - cx;
            float dy = (y + 0.5f) - cy;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist > radius) continue;

            float t = 1.0f - (dist * inv_r);
            float falloff = t * t * (3.0f - 2.0f * t); // smoothstep falloff
            float val = peak * falloff;

            if (val > grid[y][x]) {
                grid[y][x] = val;
            }
        }
    }
}
