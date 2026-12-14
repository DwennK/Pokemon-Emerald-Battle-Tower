// Offline compiler for the 4 bpp overworld. Units are GBA pixels and 16 px blocks.
#pragma once
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
#ifndef COAST_OUTPUT
#define COAST_OUTPUT "build/coast"
#endif

typedef uint8_t byte8;
typedef uint16_t half;
typedef int Color;
typedef Color Palette[16];
typedef struct
{
    int x, y;
} Pt;
enum
{
    COLS = 105,
    ROWS = 56,
    W = COLS * 16,
    H = ROWS * 16,
    FRAMES = 8
};
enum
{
    ink = 0x252953,
    white = 0xfffef2,
    cream = 0xffefb0,
    lit = 0xffd462,
    shade = 0x785471,
    red = 0xf14b61,
    spriteBlue = 0x4476cc
};
static const double pi = 3.141592653589793;
static Color field[W * H];
static bool moon;
static int frame;

static _Noreturn void fail(const char *error, const char *name)
{
    fprintf(stderr, "%s: %s\n", error, name);
    exit(EXIT_FAILURE);
}
static inline int max(int a, int b)
{
    return a > b ? a : b;
}
static inline int min(int a, int b)
{
    return a < b ? a : b;
}
static inline double clamp(double x, double low, double high)
{
    return fmin(high, fmax(low, x));
}

static inline int px(int cell)
{
    return cell * 16 + 8;
}
static inline int at(int x, int y)
{
    return y * W + x;
}
static inline bool in(int x, int y)
{
    return (unsigned)x < W && (unsigned)y < H;
}
static inline int rr(Color p)
{
    return (p >> 16) & 255;
}
static inline int gg(Color p)
{
    return (p >> 8) & 255;
}
static inline int bb(Color p)
{
    return p & 255;
}
static inline Color rgb(int r, int g, int b)
{
    return (min(255, max(0, r)) << 16) | (min(255, max(0, g)) << 8) | min(255, max(0, b));
}
static inline half native(Color c)
{
    return (rr(c) >> 3) | ((gg(c) >> 3) << 5) | ((bb(c) >> 3) << 10);
}
static inline Color unpack(half c)
{
    return rgb((c & 31) * 255 / 31, ((c >> 5) & 31) * 255 / 31, ((c >> 10) & 31) * 255 / 31);
}
static inline Color mix(Color c, Color d, int p)
{
    p = clamp(p, 0, 256);
    return rgb((rr(c) * (256 - p) + rr(d) * p) >> 8, (gg(c) * (256 - p) + gg(d) * p) >> 8,
               (bb(c) * (256 - p) + bb(d) * p) >> 8);
}
static inline Color dusk(Color c)
{
    int r = rr(c), g = gg(c), b = bb(c);
    if (g > r + 12 && g > b + 18)
        return rgb(8 + r * 33 / 100, 17 + g * 54 / 100, 34 + b * 42 / 100 + g * 23 / 100);
    if (r > 190 && r > g * 15 / 10)
        return rgb(36 + r * 70 / 100, 4 + g * 52 / 100, 32 + b * 70 / 100);
    if (g > 178 && b > 180 && r < 115)
        return rgb(14 + r / 2, 22 + g * 65 / 100, 40 + b * 87 / 100);
    if (b > g + 24 && r < 130)
        return rgb(10 + r * 37 / 100, 9 + g * 45 / 100, 36 + b * 55 / 100);
    return rgb(10 + r * 53 / 100 + g / 11, 9 + g * 45 / 100 + b / 9, 37 + b * 63 / 100 + r / 9);
}
static inline Color day(Color c)
{
    return moon ? dusk(c) : c;
}
static inline Color tone(Color sun, Color night)
{
    return moon ? night : sun;
}
static inline uint32_t noise(int x, int y, int z)
{
    uint32_t n = (uint32_t)(x) * 0x24aca223u ^ (uint32_t)(y) * 0x98765431u ^ (uint32_t)(z) * 0x59ab56c3u;
    n = (n ^ (n >> 15)) * 0x7feb352du;
    n = (n ^ (n >> 15)) * 0x846ca68bu;
    return n ^ (n >> 16);
}
static inline void dot(int x, int y, Color c)
{
    if (in(x, y))
        field[at(x, y)] = c;
}
static inline Color get(int x, int y)
{
    return in(x, y) ? field[at(x, y)] : 0;
}
static inline void dab(int x, int y, Color c, int a)
{
    if (in(x, y))
        dot(x, y, mix(get(x, y), c, a));
}
static void bar(int x, int y, int w, int h, Color c)
{
    int a = max(0, x), b = min(W, x + w);
    if (a >= b)
        return;
    for (int j = max(0, y); j < min(H, y + h); ++j)
        for (int i = a; i < b; i++)
            field[at(i, j)] = c;
}
static void line(int x, int y, int u, int v, Color c, int size)
{
    int n = max(1, max(abs(u - x), abs(v - y)));
    for (int i = 0; i <= n; i++)
    {
        int xx = lround(x + (u - x) * i / (double)(n)), yy = lround(y + (v - y) * i / (double)(n));
        bar(xx - size / 2, yy - size / 2, size, size, c);
    }
}
static void curve(int x, int y, int u, int v, int a, int b, Color c, int size)
{
    int dx = x, dy = y, n = max(10, (abs(u - x) + abs(v - y) + abs(a - u) + abs(b - v)) / 3);
    for (int i = 1; i <= n; i++)
    {
        double t = i / (double)(n), f = 1 - t;
        int xx = lround(x * f * f + 2 * u * t * f + a * t * t),
            yy = lround(y * f * f + 2 * v * t * f + b * t * t);
        line(dx, dy, xx, yy, c, size);
        dx = xx;
        dy = yy;
    }
}
static void oval(int x, int y, int rx, int ry, Color c, int a)
{
    for (int j = -ry; j <= ry; j++)
    {
        int h = rx * sqrt(fmax(0., 1. - (double)(j * j) / ((ry + .22) * (ry + .22)))) + .33;
        if (a == 256)
            bar(x - h, y + j, h * 2 + 1, 1, c);
        else
            for (int i = -h; i <= h; i++)
                dab(x + i, y + j, c, a);
    }
}
static void ring(int x, int y, int rx, int ry, Color c, int n)
{
    int q = 6 * max(rx, ry);
    for (int i = 0; i < q; i++)
        bar(x + lround(rx * cos(2 * pi * i / q)) - n / 2, y + lround(ry * sin(2 * pi * i / q)) - n / 2,
            n, n, c);
}
static void box(int x, int y, int w, int h, Color fill, Color edge, int r)
{
    for (int j = 0; j < h; j++)
    {
        int d = min(j, h - 1 - j);
        int e = max(0, r - d);
        bar(x + e, y + j, w - 2 * e, 1, edge);
        if (d)
            bar(x + e + 1, y + j, w - 2 * e - 2, 1, fill);
    }
}
static void glow(int x, int y, int rx, int ry, Color c, int alpha)
{
    for (int j = -ry; j <= ry; j++)
        for (int i = -rx; i <= rx; i++)
        {
            double d = 1. - i * i / (double)(rx * rx) - j * j / (double)(ry * ry);
            if (d > 0)
                dab(x + i, y + j, c, (int)(alpha * d * d));
        }
}
static void shine(int x, int y, Color c, int span)
{
    bar(x - span, y, span * 2 + 1, 1, c);
    bar(x, y - span, 1, span * 2 + 1, c);
    dot(x, y, white);
}
static void polygon(const Pt *points, size_t count, Color c)
{
    int low = H, high = 0;
    for (size_t i = 0; i < count; i++)
    {
        low = min(low, points[i].y);
        high = max(high, points[i].y);
    }
    for (int y = low; y <= high; y++)
    {
        int hit[48];
        size_t n = 0;
        Pt p = points[count - 1];
        for (size_t j = 0; j < count; j++)
        {
            Pt q = points[j];
            if ((p.y > y) != (q.y > y))
            {
                if (n == COUNT(hit))
                    fail("Too many intersections", "polygon");
                int x = (int)lround(p.x + (y - p.y) * (double)(q.x - p.x) / (q.y - p.y));
                size_t k = n++;
                while (k > 0 && hit[k - 1] > x)
                {
                    hit[k] = hit[k - 1];
                    k--;
                }
                hit[k] = x;
            }
            p = q;
        }
        for (size_t i = 0; i + 1 < n; i += 2)
            bar(hit[i], y, hit[i + 1] - hit[i] + 1, 1, c);
    }
}

// The existing game tools supply the map cells, metatiles, 4 bpp sprites
// and JASC palettes. Decode halfwords explicitly, including on a big-endian host.
static void readFile(const char *path, void *out, size_t bytes)
{
    FILE *fp = fopen(path, "rb");
    if (!fp)
        fail("Missing resource, run make game first", path);
    if (fread(out, 1, bytes, fp) != bytes || fgetc(fp) != EOF || ferror(fp))
        fail("Incorrect resource size", path);
    fclose(fp);
}
static void readWords(const char *path, half *words, size_t count)
{
    readFile(path, words, count * 2);
    const byte8 *p = (const byte8 *)words;
    for (size_t i = 0; i < count; i++)
        words[i] = (half)(p[2 * i] | (p[2 * i + 1] << 8));
}
static void readPalette(const char *path, Palette palette)
{
    FILE *fp = fopen(path, "r");
    char header[16];
    int version, count;
    if (!fp || fscanf(fp, "%15s%d%d", header, &version, &count) != 3 ||
        strcmp(header, "JASC-PAL") != 0 || count != 16)
        fail("Bad palette", path);
    for (int i = 0; i < count; i++)
    {
        int r, g, b;
        if (fscanf(fp, "%d%d%d", &r, &g, &b) != 3)
            fail("Truncated palette", path);
        palette[i] = rgb(r, g, b);
    }
    fclose(fp);
}

static Color sample(const byte8 *tile, int n, int x, int y, const Palette p)
{
    int offset = n * 32 + y * 4 + x / 2;
    int val = (tile[offset] >> (4 * (x & 1))) & 15;
    return val ? p[val] : -1;
}
typedef struct
{
    half blocks[72 * 72], tiles[1022 * 8];
    byte8 gfx[1020 * 32];
    Palette colors[13];
    int width;
} Tileset;
static Tileset west, east;

static void loadTileset(Tileset *set, bool right)
{
    char path[256];
    const char *names[] = {"primary/general", right ? "secondary/battle_frontier_outside_east"
                                                    : "secondary/battle_frontier_outside_west"};
    set->width = right ? 72 : 56;
    snprintf(path, sizeof(path), "pokeemerald/data/layouts/BattleFrontier_Outside%s/map.bin",
             right ? "East" : "West");
    readWords(path, set->blocks, 72 * set->width);
    for (int s = 0; s < 2; s++)
    {
        snprintf(path, sizeof(path), "pokeemerald/data/tilesets/%s/metatiles.bin", names[s]);
        readWords(path, set->tiles + s * 512 * 8, (s ? 510 : 512) * 8);
        snprintf(path, sizeof(path), "pokeemerald/build/assets/data/tilesets/%s/%s", names[s],
                 s ? "tiles.png_num_tiles_508__Wnum_tiles.4bpp" : "tiles.png.4bpp");
        readFile(path, set->gfx + s * 512 * 32, (s ? 508 : 512) * 32);
        for (int i = s ? 6 : 0; i < (s ? 13 : 6); i++)
        {
            snprintf(path, sizeof(path), "pokeemerald/data/tilesets/%s/palettes/%02d.pal", names[s], i);
            readPalette(path, set->colors[i]);
        }
    }
}

static half cellId(const Tileset *set, int x, int y)
{
    if (x < 0 || y < 0 || x >= set->width || y >= 72)
        fail("Invalid map cell", "tileset");
    return set->blocks[x + set->width * y];
}
static Color pixel(const Tileset *set, int k, int x, int y)
{
    if ((k & 1023) >= 1022)
        fail("Invalid metatile", "tileset");
    for (int layer = 4; layer >= 0; layer -= 4)
    {
        half v = set->tiles[(k & 1023) * 8 + layer + (y / 8) * 2 + x / 8];
        if ((v & 1023) >= 1020 || (v >> 12) >= 13)
            fail("Invalid tile or palette", "tileset");
        Color c = sample(set->gfx, v & 1023, (x & 7) ^ ((v & 1024) ? 7 : 0),
                         (y & 7) ^ ((v & 2048) ? 7 : 0), set->colors[v >> 12]);
        if (c != -1)
            return c;
    }
    return -1;
}

typedef struct
{
    byte8 tiles[64 * 64 / 2];
    Palette colors;
} Mon;
static Mon milotic, wingull, azurill, bellossom, lotad, machop, makuhita;

static void loadMon(Mon *mon, const char *name)
{
    char path[256];
    snprintf(path, sizeof(path), "pokeemerald/build/assets/graphics/pokemon/%s/front.png.4bpp", name);
    readFile(path, mon->tiles, sizeof(mon->tiles));
    snprintf(path, sizeof(path), "pokeemerald/graphics/pokemon/%s/normal.pal", name);
    readPalette(path, mon->colors);
}
static void drawMon(const Mon *mon, int x, int y, int size, bool mirror, bool stone)
{
    for (int j = 0; j < size; j++)
        for (int i = 0; i < size; i++)
        {
            int u = i * 64 / size, v = j * 64 / size;
            if (mirror)
                u = 63 - u;
            int c = sample(mon->tiles, (v / 8) * 8 + u / 8, u & 7, v & 7, mon->colors);
            if (c != -1)
            {
                Color out = day(c);
                if (stone && moon)
                    out = mix(out, c, 114);
                dot(x + i - size / 2, y + j - size / 2, out);
            }
        }
}
