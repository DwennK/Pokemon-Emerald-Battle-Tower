#pragma once
#include "canvas.h"

static const int dockX = 47, dockY = 39;
static const int hub = 47, basin = 29;
static const int tower = 76, dojo = 88;
static half solid[COLS * ROWS];
static int shore[W * H], river[W * H];
enum Land
{
    SEA,
    FOREST,
    BEACH,
    ROAD,
    CLIFF,
    STREAM,
    GARDEN
};
static byte8 ground[W * H];
static inline bool on(int x, int y)
{
    return (unsigned)x < COLS && (unsigned)y < ROWS;
}
static inline void block(int x, int y, half tile)
{
    if (on(x, y))
        solid[y * COLS + x] = tile;
}
static void wall(int x, int y, int w, int h, half t)
{
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            block(i, j, t);
}
static inline double patch(double x, double y, double u, double v, double rx, double ry)
{
    double i = (x - u) / rx, j = (y - v) / ry;
    return (1 - sqrt(i * i + j * j)) * fmin(rx, ry);
}
static inline double segment(double x, double y, double a, double b, double c, double d)
{
    double t =
        clamp(((x - a) * (c - a) + (y - b) * (d - b)) / ((c - a) * (c - a) + (d - b) * (d - b)), 0., 1.);
    x -= a + (c - a) * t;
    y -= b + (d - b) * t;
    return sqrt(x * x + y * y);
}
// Coast seen from above, in the same coordinate space as the two maps.
// The jetty, canyon, promontories and two beaches have no rectangular rim.
static double coast(double x, double y)
{
    double i =
        x + .39 * sin(y * 1.31 + x * .24) + .20 * cos(y * 2.26 - x * .6) + .10 * sin(4.4 * y + x * 2.3);
    double j =
        y + .4 * sin(x * .65 + y * .34) + .14 * cos(x * 2.07 - y * .51) + .1 * sin(x * 3.27 + y * 2.9);
    const double values[] = {patch(i, j, 32, 14, 16, 12.9),   patch(i, j, 42, 16, 19, 13.4),
                             patch(i, j, 55, 17, 15, 13),     patch(i, j, 70, 16, 15, 11.7),
                             patch(i, j, 86, 15, 14.3, 10),   patch(i, j, 91, 25, 11, 11.6),
                             patch(i, j, 79, 25, 18.6, 11.2), patch(i, j, 62, 23, 12.2, 10.8),
                             patch(i, j, 45, 24, 15.2, 12.3), patch(i, j, 47, 29, 15.7, 8.45),
                             patch(i, j, 28, 23, 11.5, 8.3),  patch(i, j, 21, 29, 14, 6.6),
                             patch(i, j, 17, 36, 11.5, 8),    patch(i, j, 18.3, 40, 7.6, 8.4),
                             patch(i, j, 27, 34, 8.1, 3.5),   patch(i, j, 83.5, 34, 5.4, 5.7),
                             patch(i, j, 87, 39.4, 5.5, 5),   patch(i, j, 92, 44, 6.3, 6.7),
                             patch(i, j, 94, 48, 6, 4.1),     3.25 - segment(i, j, 79, 33, 94, 48),
                             patch(i, j, 92, 36, 5, 2.9)};
    double largest = values[0];
    for (size_t k = 1; k < COUNT(values); k++)
        largest = fmax(largest, values[k]);
    return largest;
}
static double stream(double x, double y)
{
    double cx = 53.25 + clamp((y - 9) * .36, 0., 9.) + 1.25 * sin(y * .61) - .35 * cos(y * 1.67);
    double s = 2.28 + .32 * sin(.84 * y) + .3 * cos(1.45 * y);
    if (y >= 21 && y < 35 && x < 56.5)
        return -19;
    const double values[] = {s - fabs(x - cx), patch(x, y, 54.7, 12, 4.45, 2.36),
                             patch(x, y, 59.4, 20, 3.7, 2.3)};
    double largest = values[0];
    for (size_t k = 1; k < COUNT(values); k++)
        largest = fmax(largest, values[k]);
    return largest;
}
static bool sand(double x, double y)
{
    return (x < 34 && y > 32 + sin(x * .43) + cos(x * .84)) ||
           (x > 62 && x < 80 && y > 32.8 + sin(x * .54));
}
static bool avenue(double x, double y)
{
    double orbit = patch(x, y, hub, basin, 10.2, 5.44);
    return fabs(orbit) < 1.23 || segment(x, y, 38, 34, 56, 34) < .89 ||
           segment(x, y, 38, 22, 38, 34) < .99 || segment(x, y, 56, 24, 56, 34) < .93 ||
           segment(x, y, 37, 11, 37, 21) < .96 || segment(x, y, 37, 11, 50, 11) < .9 ||
           segment(x, y, 47, 34, 47, 39) < 1.65 || segment(x, y, 13, 22, 59, 22) < 1.59 ||
           segment(x, y, 30, 20, 30, 27) < 1.3 || segment(x, y, 8, 29, 38, 29) < 1.37 ||
           segment(x, y, 30, 29, 30, 22) < 1.3 || segment(x, y, 58, 22, 67, 22) < 1.7 ||
           segment(x, y, 66, 22, 74, 19) < 1.46 || segment(x, y, 74, 19, 87, 19) < 1.46 ||
           segment(x, y, 87, 19, 94, 16) < 1.32 || segment(x, y, 65, 22, 65, 29) < 1.43 ||
           segment(x, y, 57, 29, 65, 29) < 1.28 || segment(x, y, 66, 29, 72, 32) < 1.31 ||
           segment(x, y, 80, 19, 80, 32) < 1.05 ||
           segment(x, y, 69, 32, 87, 32) < 1.14 || segment(x, y, 75, 19, 76, 17) < 2 ||
           segment(x, y, 88, 29, 88, 32) < 1.92 || segment(x, y, 77, 32, 91, 46) < 1.13 ||
           segment(x, y, 91, 46, 94, 48) < 1.2 || segment(x, y, 94, 48, 94, 50) < 2.4 ||
           segment(x, y, 35, 10, 42, 8) < 1.16 || segment(x, y, 63, 11, 65, 21) < 1.18 ||
           segment(x, y, 48, 8, 68, 12) < .9 || segment(x, y, 17, 19, 22, 9) < 1.2 ||
           segment(x, y, 22, 9, 27, 6) < 1.1 || segment(x, y, 24, 22, 21, 28) < 1 ||
           segment(x, y, 15, 29, 12, 32) < .9 || segment(x, y, 26, 28, 29, 33) < 1;
}
static void relief(void)
{
    for (int j = 0; j < H; j++)
        for (int i = 0; i < W; i++)
        {
            double x = (i - 8) / 16., y = (j - 8) / 16.;
            int n = at(i, j), c = lround(coast(x, y) * 16), r = lround(stream(x, y) * 16);
            shore[n] = c;
            river[n] = r;
            int salt = (int)(noise(i / 3, j / 3, 0) % 5) - 2;
            bool sandbar = sand(x, y) && c < 49;
            // The rock terraces behind the cascade have a narrow headwater.
            if (c < 0)
                ground[n] = SEA;
            else if (r >= -4 && y >= 5 && y <= 35)
                ground[n] = STREAM;
            else if (!sandbar && c < 15 + salt)
                ground[n] = CLIFF;
            else if (sandbar || sand(x, y))
                ground[n] = BEACH;
            else if (avenue(x + salt * .035, y + salt * .025))
                ground[n] = ROAD;
            else
                ground[n] = FOREST;
        }
    for (int j = 0; j < ROWS; j++)
        for (int i = 0; i < COLS; i++)
        {
            int n = at(px(i), px(j));
            bool clear = true;
            for (int dx = -4; dx <= 4; dx += 8)
                for (int dy = -5; dy <= 5; dy += 10)
                {
                    int kind = ground[at(px(i) + dx, px(j) + dy)];
                    if (kind == SEA || kind == STREAM || kind == CLIFF)
                        clear = false;
                }
            block(i, j, clear ? 0x3001 : (ground[n] == SEA ? 0x570 : 0x401));
        }
}
static Color ocean(int x, int y, int c, int seed)
{
    int t = (x * 3 + y * 5 + (int)(noise(x / 24, y / 10, 0) % 15)) & 31;
    int crest = abs((y + ((x / 4 + 1) & 3) + x / 32) % 14 - 6);
    Color col = tone(0x3264ca, 0x091c63);
    if (crest < 2 && t < 21)
        col = tone(0x4076d4, 0x142d75);
    if (c > -51 + seed)
        col = tone(0x2586d5, 0x11397c);
    if (c > -33 + seed * 2)
        col = tone(0x21abdf, 0x165398);
    if (c > -21 + seed)
        col = tone(0x4bd4e4, 0x1587b3);
    if (c > -10 + seed)
        col = tone(0x88edf1, 0x46bcd6);
    if (c > -4 + seed || ((t == 7 || t == 8) && c > -19))
        col = tone(0xeefff9, 0x8df7ff);
    if (c < -22 && ((y + (x / 3 & 3) + x / 12) % 29 == 0) && (x % 22 < 7))
        col = mix(col, 0xb6faff, 50);
    return col;
}
static Color cliff(int x, int y, int h)
{
    int depth = (x + y / 4 + (int)(noise(x / 8, y / 14, 0) % 4)) % 14;
    int shade = depth <= 2 ? 3 : depth < 5 ? 2 : depth < 10 ? 1 : 0;
    if (h < 4 || (h < 8 && depth < 6))
        shade = min(4, shade + 1);
    if (h > 12)
        shade = max(0, shade - 1);
    if ((x + y * 3) % 11 == 0)
        shade = max(0, shade - 1);
    static const Color p[] = {0xf2b78c, 0xce8565, 0xa65f5c, 0x764b56, 0x543d54};
    return day(p[shade]);
}
static void backdrop(void)
{
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++)
        {
            int n = at(x, y), c = shore[n], r = river[n], seed = (int)(noise(x / 3, y / 3, 0) % 5) - 2;
            uint32_t grain = noise(x, y, 0);
            Color col = 0;
            switch (ground[n])
            {
            case SEA:
                col = ocean(x, y, c, seed);
                break;
            case STREAM:
                if (r < 0)
                    col = cliff(x, y, 7);
                else if (r < 4 + seed)
                    col = tone(0xebfff5, 0x8df7ff);
                else if (r < 12 + seed)
                    col = tone(0x6cdce8, 0x239ecc);
                else
                    col =
                        tone(((x + (y / 6) % 4) % 19 < 2 && y % 7 < 4) ? 0x6cdce8 : 0x2aa9e7, 0x165398);
                break;
            case CLIFF:
                col = cliff(x, y, c);
                break;
            case BEACH:
                col = c < 4 + seed    ? tone(0xfefff9, 0x75cbdf)
                      : c < 12 + seed ? day(0xffeebf)
                                      : day(0xf8d194);
                if (grain % 31 == 0)
                    col = day(0xe9b07a);
                else if (grain % 23 == 1)
                    col = day(0xffecba);
                break;
            case FOREST:
                col = day(0x86d982);
                if (c < 21 || (r >= -11 && y >= 90 && y < 560))
                    col = day(0x61b96b);
                if ((grain & 31) == 1)
                    col = day(0xc7ee85);
                else if ((grain & 15) == 3)
                    col = day(0x6ec778);
                if ((x % 9 == 0 || x % 9 == 3) && y % 8 == 4)
                    col = day(0x71c475);
                break;
            case ROAD:
            {
                int h = (y + (int)(noise(x / 10, y / 10, 0) % 3)) % 10;
                int k = (x + ((y / 10) % 2) * 6) % 12;
                col = day((h == 0 || k == 0) && (grain % 4 != 0) ? 0xe5bd99 : 0xffe5b9);
                if (grain % 36 == 3)
                    col = day(0xfff7d2);
                if (grain % 39 == 7)
                    col = day(0xf1cda0);
                break;
            }
            }
            field[n] = col;
        }
    // Small clusters break up the lawn without adding field encounters.
    for (int i = 0; i < 7400; i++)
    {
        int x = noise(i, 29, 0) % (W - 5) + 2, y = noise(i, 43, 0) % (H - 5) + 2;
        if (ground[at(x, y)] == FOREST)
        {
            line(x - 2, y - 2, x, y, day(0x54b76b), 1);
            line(x + 1, y, x + 2, y - 2, day(0x61ba67), 1);
            dot(x, y - 1, day(0xc6f18c));
            dot(x + 2, y - 2, day(0xb6f483));
        }
        else if (ground[at(x, y)] == BEACH)
        {
            bar(x, y, 3, 1, day(0xde9a69));
            bar(x, y - 1, 2, 1, day(0xffedba));
        }
    }
}
static void ripples(void)
{
    for (int i = 0; i < 1250; i++)
    {
        int x = noise(i, 43, 0) % (W - 12) + 6, y = noise(i, 5, 0) % (H - 8) + 4;
        int v = ground[at(x, y)];
        if (v != SEA && v != STREAM)
            continue;
        if (x >= 16 * 37 && x < 16 * 58 && y > 16 * 37 && y < 16 * 41)
            continue;
        if ((y >= 16 * 21 && y < 16 * 24) || (y >= 16 * 28 && y < 16 * 31) ||
            (y >= 16 * 10 && y < 16 * 13))
            continue;
        int k = (i + frame) & 7;
        bool bank = v == STREAM || shore[at(x, y)] > -31;
        if (!bank && k > 2)
            continue;
        if (v == STREAM)
            y += k;
        else
            x += k / 2;
        Color c = bank ? tone(0xb4f6ed, 0x52cfea) : tone(0x659fe9, 0x20479a);
        if (k == 0 && i % 4 == 2)
            shine(x, y, c, 2);
        else
            bar(x - 2, y, 2 + min(k, 7 - k), 1, c);
    }
}
static void rock(int x, int y, int w, bool water)
{
    if (water)
    {
        oval(x, y + 2, w + 5, 6, tone(0x2a95d8, 0x0d417f), 256);
        ring(x, y + 2, w + 6, 6, tone(0x7debea, 0x48c3e9), 1);
        for (int i = -1; i <= 1; i++)
            bar(x - 3 + i * 9, y + 7 - 2 * abs(i), 5, 1, white);
    }
    oval(x, y, w + 1, 6, day(0x533c54), 256);
    Color a = day(water ? 0x474b79 : 0x795059), b = day(water ? 0x676b97 : 0xb67063),
          c = day(water ? 0x9d98bd : 0xe89c73);
    {
        const Pt points[] = {{x - w, y},     {x - w + 3, y - w / 2}, {x - 2, y - w}, {x + 3, y - w},
                             {x + w, y - 3}, {x + w - 3, y + 3},     {x - 4, y + 4}};
        polygon(points, COUNT(points), a);
    }
    {
        const Pt points[] = {{x - w + 2, y}, {x - w + 4, y - w / 2}, {x - 2, y - w},
                             {x + 3, y - w}, {x + 6, y - 6},         {x - 3, y + 3}};
        polygon(points, COUNT(points), b);
    }
    line(x - w + 5, y - w / 2, x - 2, y - w, c, 3);
    line(x - 1, y - w, x + 2, y - w, c, 2);
    line(x - 6, y - 1, x - 3, y - w / 2, c, 2);
    dot(x + 5, y - 6, c);
    dot(x + 6, y - 7, c);
}
static void brook(void)
{
    for (int y = px(4); y <= px(10); y++)
    {
        int j = y - px(4);
        int x = px(53) + (int)(3 * sin(j * .1));
        int w = 16 + max(0, j - 80) / 2;
        for (int i = -w; i <= w; i++)
        {
            double t = sin(i * .41 + y * .04);
            Color c = abs(i) > w - 3 || !(j % 47) ? 0xb5fff6
                      : t > .35                   ? 0x61ddff
                      : t > -.25                  ? 0x48b4f8
                                                  : 0x278dd5;
            dot(x + i, y, day(c));
        }
    }
    for (int i = -21; i <= 21; i += 2)
    {
        int y = (frame * 10 + noise(i, 4, 0) % 86) % 83;
        bar(px(53) + i, px(4) + y, 1 + (i % 3 == 0), 4 + noise(i, 2, 0) % 8, white);
        oval(px(53) + i, px(10) + noise(i, 8, 0) % 4, 3, 3 + noise(i, frame, 0) % 5, white, 256);
    }
    for (int i = 0; i < 22; i++)
    {
        int t = (frame + i) & 7;
        int x = px(53) + (i % 2 ? -1 : 1) * (15 + t + (int)(noise(i, 2, 0) % 9));
        int y = px(10) - t * (7 - t) + (int)(noise(i, 4, 0) % 5);
        oval(x, y, 1, 1, white, 256);
    }
    ring(px(53), px(10) + 4, 27 + frame, 4 + frame / 2, tone(0xe5ffff, 0x80edff), 2);
}
static void post(int x, int y, int h)
{
    box(x - 4, y - h, 9, h + 1, day(0xb57545), day(0x5b3948), 1);
    bar(x - 2, y - h + 2, 2, h - 3, day(0xf4ad65));
    bar(x + 2, y - h + 3, 1, h - 4, day(0x875341));
    oval(x, y - h, 4, 2, day(0x633d44), 256);
    oval(x, y - h, 3, 1, day(0xffdc8c), 256);
}
static void bridge(int a, int b, int y)
{
    // y and y+1 carry the player, the two handrails have solid colliders.
    int x = 16 * a, z = 16 * (b + 1), top = y * 16;
    bar(x, top - 5, z - x, 44, day(0x5b394b));
    bar(x, top + 31, z - x, 5, day(0xb96949));
    for (int i = x + 1; i < z - 2; i += 8)
    {
        bar(i, top, 7, 31, day(i % 16 == 1 ? 0xf2af68 : 0xdf9055));
        bar(i, top, 1, 31, day(0xffd487));
        bar(i + 4, top + 6, 1, 13 + noise(i, y, 0) % 10, day(0xc17b4a));
        dot(i + 2, top + 1, ink);
        dot(i + 2, top + 29, ink);
    }
    for (int j = top - 6; j <= top + 37; j += 43)
    {
        box(x - 3, j - 6, z - x + 7, 5, day(0xd78d4d), day(0x683f3e), 1);
        bar(x - 2, j - 5, z - x + 5, 1, day(0xffce85));
        for (int i = x; i <= z; i += 16)
            post(i, j + 3, 14);
        post(z, j + 3, 14);
    }
    wall(a, y - 1, b - a + 1, 4, 0x401);
    wall(a, y, b - a + 1, 2, 0x305e);
}
static void quay(void)
{
    const int x = px(dockX), y = px(dockY);
    wall(46, 34, 3, 5, 0x305e);
    for (int j = y - 66; j < y - 12; j += 7)
    {
        box(x - 24, j, 49, 8, day(0xe49d55), day(0x8d4b38), 1);
        bar(x - 22, j + 1, 45, 1, day(0xffcb7b));
    }
    bridge(37, 57, 38);
    wall(46, 36, 3, 3, 0x305e);
    bar(x - 22, y - 28, 45, 5, day(0xeca45d));
    for (int i = 0; i < 4; i++)
    {
        box(x - 23, y - 45 + 7 * i, 47, 8, day(0xe89d58), day(0x985536), 1);
        bar(x - 21, y - 44 + 7 * i, 43, 1, day(0xffc777));
    }
    for (int i = -25; i <= 25; i += 50)
        post(x + i, y - 21, 20);
    for (int i = -120; i <= 125; i += 245)
    {
        int u = x + i;
        oval(u, y + 21, 8, 8, ink, 256);
        oval(u, y + 21, 7, 7, white, 256);
        oval(u, y + 21, 4, 4, day(0x905047), 256);
        for (int d = -1; d <= 1; d += 2)
        {
            bar(u + 5 * d - 1, y + 20, 3, 3, red);
            bar(u - 1, y + 5 * d + 20, 3, 3, red);
        }
    }
}
