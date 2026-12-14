#pragma once
#include "terrain.h"

static void flower(int x, int y, int seed)
{
    Color base = day(0x377e46), light = day(0x7cc956);
    Color a = day(seed % 3 == 0 ? 0xff5367 : seed % 3 == 1 ? 0xff92ca : 0xffb434);
    line(x - 4, y - 2, x, y, base, 2);
    line(x + 4, y - 3, x, y, base, 2);
    line(x - 3, y - 3, x, y - 1, light, 1);
    line(x + 3, y - 4, x, y - 1, light, 1);
    oval(x, y - 4, 3, 3, day(0x99505a), 256);
    for (int i = -1; i <= 1; i += 2)
        for (int j = -1; j <= 1; j += 2)
            bar(x + i - 1, y - 5 + j, 3, 3, a);
    bar(x - 2, y - 6, 3, 1, day(0xfff4c8));
    dot(x + 1, y - 6, white);
    bar(x - 1, y - 4, 2, 2, day(0xffe056));
}
static void shrub(int x, int y, int r, int flowers)
{
    int t = r * 3 / 4;
    oval(x + 1, y + 4, r + 3, t, day(0x29664c), 110);
    oval(x, y, r, t, day(0x29523d), 256);
    oval(x, y - 2, r - 1, t - 2, day(0x3c9545), 256);
    for (int j = -t; j < t - 3; j += 3)
    {
        int dx = (int)((r - 2) * sqrt(1. - j * j / (double)(t * t)));
        for (int i = -dx + 1; i <= dx; i += 4)
        {
            int u = x + i + noise(x + i, y + j, 0) % 3, v = y + j + noise(y + j, x + i, 0) % 3 - 1;
            Color c = day(j < t / 4 ? 0x82ca54 : 0x58ab4f);
            bar(u - 2, v - 1, 4, 2, day(0x236d3d));
            bar(u - 1, v, 2, 2, day(0x29523d));
            bar(u - 2, v - 2, 4, 2, c);
            bar(u - 1, v, 2, 1, c);
            dot(u - 2, v - 2, day(j < 0 ? 0xceee68 : 0x99e35e));
            dot(u - 1, v - 3, day(0xbcf071));
        }
    }
    if (flowers)
        for (int j = 0; j < 3; j++)
            flower(x + j * 7 - 7, y + (int)(noise(x + j, y, 0) % 7) - 1, flowers + j / 2);
}
static void leaf(int u, int v, int size, int dx, int dy, int arch, int k)
{
    int aa = abs(dx) > abs(dy);
    for (int z = 0; z < 2; z++)
        for (int q = 0; q <= 48; q++)
        {
            double t = q / 48.;
            int a = lround(u + dx * t), b = lround(v + dy * t - 4 * t * (1 - t) * arch);
            int r = (int)((4.5 + size * .8) * sin(pi * t)) + (z ? 0 : 2);
            if (q % 11 < 2 && q > 21)
                r = max(0, r - 2);
            for (int j = -r; j <= r; j++)
            {
                Color c = 0x174333;
                if (z)
                    c = (j <= -r + 1 ? 0xa5e438
                         : j < 0     ? 0x61bb3b
                         : j == 0    ? 0xdef253
                         : j < r - 1 ? 0x31993e
                                     : 0x236940);
                if (z && k % 3 == 1 && j < 0)
                    c = mix(c, 0x9cf230, 64);
                dot(a + (aa ? 0 : j), b + (aa ? j : 0), day(c));
            }
        }
}
static void palm(int cellX, int cellY, int size, int lean)
{
    int x = px(cellX), y = px(cellY) + 5;
    int h = 28 + size * 10, w = 18 + size * 5;
    oval(x + 3, y, 13, 5, day(0x25524c), 110);
    oval(x + 9, y - 4, 18, 5, day(0x23513c), 72);
    int u = x + lean * (5 + size * 2), v = y - h;
    for (int j = 0; j < h; j++)
    {
        int dx = x + lean * (int)((j / (double)(h)) * (j / (double)(h)) * (5 + size * 2));
        int r = 3 + (j < 12) + (j < 4);
        bar(dx - r, y - j, 2 * r + 1, 1, day(0x57343c));
        bar(dx - r + 1, y - j, 2 * r - 2, 1, day(j % 7 == 1 ? 0x814344 : 0xb1663f));
        if (j % 7 != 1)
            bar(dx - r + 2, y - j, 2, 1, day(j % 7 == 0 ? 0xffde7d : 0xef9a4d));
    }
    line(x - 7, y + 1, x, y - 5, day(0x704438), 2);
    line(x + 7, y + 1, x + 2, y - 4, day(0x7c4338), 2);
    // Fronds are individual pointed, notched leaves following a curved rib.
    for (int d = -1; d <= 1; d += 2)
        leaf(u, v, size, d * (w - 5), -10, 8, 1);
    for (int d = 1; d >= -1; d -= 2)
        leaf(u, v, size, d * (w + 1), 1, 12, 2);
    leaf(u, v, size, lean * 5, -w + 5, 3, 2);
    for (int d = -1; d <= 1; d += 2)
        leaf(u, v, size, d * (w - 4), 12, 11, 3);
    for (int d = -1; d <= 1; d += 2)
        leaf(u, v, size, d * 9, w - 6, 5, 4);
    for (int j = -1; j <= 1; j += 2)
    {
        oval(u + 3 * j, v + 4, 4, 4, day(0x47342d), 256);
        oval(u + 3 * j, v + 3, 3, 3, day(0xa75632), 256);
        bar(u + 3 * j - 2, v + 1, 3, 2, day(0xed9c39));
    }
    block(cellX, cellY, 0x401);
    block(cellX, cellY - 1, 0x401);
}
static void lamp(int x, int y, int height)
{
    const int t = y - height;
    oval(x + 2, y + 2, 6, 2, day(0x462e47), 90);
    box(x - 3, t, 7, height + 1, day(0x59677c), day(ink), 1);
    bar(x - 1, t, 2, height - 2, day(0xc5cbd6));
    bar(x - 4, y - 1, 10, 2, day(0x434563));
    box(x - 5, t - 9, 11, 13, day(0xf89e34), day(ink), 3);
    oval(x, t - 3, 3, 4, tone(0xffecaa, 0xffe35a), 256);
    bar(x - 2, t - 7, 3, 4, white);
    bar(x - 4, t + 3, 9, 2, day(0xab693f));
    if (moon)
    {
        glow(x, t - 3, 19, 20, 0xffb735, 118);
        glow(x, y + 4, 39, 24, 0xffcb63, 147);
        oval(x, t - 3, 2, 4, 0xfffca7, 256);
    }
}
static void bunting(int x, int y, int count, int slope)
{
    int w = 16 * count;
    lamp(x, y, 34);
    lamp(x + w, y + slope, 34);
    curve(x, y - 31, x + w / 2, y - 11 + slope / 2, x + w, y - 31 + slope, day(ink), 2);
    for (int j = 0; j < count; j++)
    {
        double t = (j + .5) / (double)(count);
        int u = x + j * 16 + 8, v = y - 30 + (int)(t * slope + 40 * t * (1. - t));
        Color c = (Color[]){red, 0xffd439, 0x55dbed, 0xff9757, 0x83dd68}[j % 5];
        if (moon)
        {
            glow(u, v + 3, 10, 10, c, 140);
            oval(u, v + 2, 3, 4, c, 256);
            dot(u, v + 1, white);
            bar(u - 1, v + 1, 2, 3, cream);
        }
        else
        {
            {
                const Pt points[] = {{u - 6, v}, {u + 6, v}, {u + 1, v + 10}};
                polygon(points, COUNT(points), ink);
            }
            {
                const Pt points[] = {{u - 5, v}, {u + 5, v}, {u + 1, v + 8}};
                polygon(points, COUNT(points), c);
            }
            line(u - 4, v + 1, u + 3, v + 1, mix(c, white, 110), 1);
        }
    }
}
static void flag(int x, int y, int t)
{
    bar(x - 1, y - 30, 4, 32, day(ink));
    bar(x, y - 30, 2, 29, day(0xdce4ed));
    oval(x, y - 31, 2, 2, day(0xffd526), 256);
    for (int i = 0; i < 18; i++)
    {
        int dy = (int)(2 * sin(i * .33 + t * .785));
        bar(x + 2 + i, y - 29 + dy, 1, 11, day(0xd67f2e));
        bar(x + 2 + i, y - 29 + dy, 1, 9, day(0xffd250));
        if (i > 2 && i < 15)
            bar(x + 2 + i, y - 28 + dy, 1, 6, white);
    }
}
static void sign(int a, int b)
{
    int x = px(a), y = px(b) + 6;
    box(x - 5, y - 11, 10, 13, day(0x8b524a), day(ink), 1);
    box(x - 7, y - 14, 15, 12, day(0x677397), day(ink), 1);
    bar(x - 6, y - 13, 12, 8, day(0xfffbe7));
    bar(x - 4, y - 12, 8, 2, day(red));
    bar(x - 4, y - 9, 8, 1, day(0x7586b7));
    bar(x - 4, y - 7, 6, 1, day(0x7586b7));
    block(a, b, 0x403);
}
static void stamp(const Tileset *src, int x, int y, int u, int v, int w, int h, int role)
{
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++)
        {
            int k = cellId(src, u + i, v + j);
            if (role != 0 && (k & 1023) < 512)
                continue;
            if (role == 0 && ((k & 1023) == 0x170 || (k & 1023) == 0x190 || (k & 1023) == 0x192 ||
                              (k & 1023) == 0x19a || (k & 1023) == 0x198 || (k & 1023) == 0x189))
                continue;
            if (role == 0 && ((i < 2 && j > 15) || i == 0 || (i == 14 && j > 12)))
                continue;
            if (role == 4 && j > 15 && (i < 6 || i > 10))
                continue;
            if (role == 0 && j >= 21)
                continue;
            if (role == 0 && i >= 12 && j >= 17)
                continue;
            if (role == 0 && (i <= 2 || i >= 13) && j == 0)
                continue;
            for (int q = 0; q < 256; q++)
            {
                int a = (x + i) * 16 + (q % 16), b = (y + j) * 16 + q / 16;
                int c = pixel(src, k, q % 16, q / 16);
                if (c < 0)
                    continue;
                bool grass = gg(c) > rr(c) + 20 && gg(c) > bb(c) + 10;
                if (role && grass && (j < 4 || i < 2 || i >= w - 2 || j >= h - 2) && role != 4)
                    continue;
                Color value = day(c);
                if (moon)
                {
                    if (role == 1 && (j == 10 || j == 11 || j == 12) && bb(c) > 174 && rr(c) < 131 &&
                        gg(c) > 127)
                        value = gg(c) > 180 ? 0xffeb9b : 0xffbb49;
                    if (role == 2 && j == 3 && rr(c) > 185 && gg(c) > 190)
                        value = 0xffe589;
                    if (role == 3 && (j == 5 || j == 6 || j == 7) && rr(c) > 198 && gg(c) > 181)
                        value = 0xffdc79;
                    if (role == 4 && bb(c) > 155 && rr(c) < 120 && gg(c) > 121)
                    {
                        value =
                            (((b + 3) % 16 == 0) || (b % 32 == 0)) ? 0xffbf52 : mix(value, 0x3189f5, 82);
                    }
                    if (role == 4 && j >= 13 && j < 15 && bb(c) > 149 && gg(c) > 145 && rr(c) < 194)
                        value = 0xffdc7a;
                    if (role == 5 && j > 3 && rr(c) > 203 && gg(c) > 165 && bb(c) > 100)
                        value = 0xffd76e;
                    if (role == 6 && j > 2 && bb(c) > 170 && rr(c) < 160)
                        value = 0xffe796;
                    if (role == 0 && rr(c) > 200 && gg(c) > 148 && bb(c) < 90)
                        value = 0xf9b83e;
                }
                dot(a, b, value);
            }
        }
}
static void buildings(void)
{
    // Facades come from the two original Frontier layouts. Keep their original
    // metatile IDs at the entrance for the native door and warp scripts.
    // Seviper's original head, tail, open mouth, red steps and planted moat.
    stamp(&west, 0, 7, 34, 16, 15, 23, 0);
    wall(0, 6, 15, 21, 0x570);
    for (int y = 1; y < 21; y++)
        for (int x = 3; x <= 12; x++)
        {
            int k = cellId(&west, 34 + x, 16 + y);
            if ((k & 1023) < 0x170 || ((k & 1023) > 0x1ff && (k & 1023) != 0x3ea))
                block(x, 7 + y, (k & 1024) ? 0x401 : 0x3001);
        }
    wall(6, 20, 5, 5, 0x3001);
    wall(8, 23, 5, 2, 0x3001);
    wall(8, 23, 1, 7, 0x305e);
    // Recreate the closed stone rim where the old map once continued west.
    for (int i = 2; i < 14; i++)
        for (int q = 0; q < 256; q++)
        {
            if (q / 16 < 14)
                continue;
            int c = pixel(&west, cellId(&west, 34 + i, 15), q % 16, q / 16);
            if (c != -1)
                dot(i * 16 + q % 16, 6 * 16 + q / 16, day(c));
        }
    wall(8, 19, 1, 1, 0x3ea);
    // Twin bridges out of the garden connect to reception and the beach.
    bridge(12, 17, 22);
    wall(8, 22, 5, 2, 0x305e);
    for (int y = px(25); y < px(29); y += 7)
    {
        box(px(8) - 12, y, 25, 8, day(0xcf9356), day(0x703b40), 0);
        bar(px(8) - 11, y + 1, 23, 2, day(0xffe3a2));
    }
    wall(8, 25, 1, 5, 0x305e);
    // Main promenade
    stamp(&west, 18, 17, 44, 41, 6, 4, 2);
    stamp(&west, 24, 7, 13, 4, 13, 14, 1);
    stamp(&west, 38, 12, 4, 30, 15, 9, 3);
    stamp(&east, 68, 3, 8, 0, 17, 18, 4);
    stamp(&east, 82, 23, 33, 23, 13, 9, 5);
    stamp(&east, 67, 26, 32, 8, 7, 6, 6);
    wall(18, 17, 6, 4, 0x401);
    wall(24, 7, 13, 14, 0x401);
    wall(38, 12, 15, 9, 0x401);
    wall(68, 3, 17, 15, 0x401);
    wall(82, 23, 13, 8, 0x401);
    wall(67, 26, 7, 5, 0x401);
    wall(18, 21, 39, 3, 0x305e);
    wall(73, 18, 7, 3, 0x305e);
    wall(86, 30, 5, 3, 0x305e);
    wall(69, 31, 3, 2, 0x305e);
    block(19, 20, 0x7fc);
    block(30, 20, 0x68a);
    block(45, 20, 0x663);
    block(76, 17, 0x729);
    block(88, 29, 0x691);
    block(70, 30, 0x3354);
    block(70, 29, 0x401);
    block(88, 28, 0x401);
    block(76, 16, 0x401);
    // Make the ridge and rooflines read from the upper terraces.
    // Close the tower at the skyline instead of cutting the original
    // upper storeys at their source-map boundary.
    for (int i = 0; i < 17; i++)
    {
        int a = (68 + i) * 16;
        int h = 8 + (i == 1 || i == 2 || i == 14 || i == 15 ? 15 : 0) + (i == 5 || i == 11 ? 6 : 0);
        box(a, 48 - h, 16, h + 3, day(i < 3 || i > 13 ? 0xc55549 : 0x659cc4), day(0x313a64), 0);
        bar(a + 1, 49 - h, 14, 3, day(0xe5ecff));
        bar(a + 2, 52 - h, 2, h - 2, day(0x9db4d8));
        if (moon)
            bar(a + 2, 55 - h, 12, 1, 0xffcf57);
    }
    if (moon)
        for (int j = 0; j < 11; j++)
        {
            for (int i = 0; i < 3; i++)
            {
                int u = 1167 + i * 37, v = 65 + j * 16;
                bar(u, v, 32, 1, 0xffc544);
                if (j % 3 == i)
                    bar(u, v - 2, 32, 2, 0xffec9a);
            }
        }
    static const int flags[] = {68, 73, 79, 84};
    for (size_t i = 0; i < COUNT(flags); i++)
        flag(px(flags[i]), px(3), 0);
    for (int a = 28; a <= 32; a += 2)
        flag(px(a), px(8), 0);
    if (moon)
    {
        static const int doors[] = {21, 30, 45};
        for (int y = 21; y <= 23; y += 2)
            for (size_t i = 0; i < COUNT(doors); i++)
                glow(px(doors[i]), px(y) - 2, 51, 29, 0xffbe62, 143);
    }
    static const Pt signs[] = {{28, 21}, {21, 21}, {43, 21}, {74, 19},
                               {84, 31}, {67, 31}, {11, 21}, {54, 21}};
    for (size_t n = 0; n < COUNT(signs); n++)
    {
        int x = signs[n].x, y = signs[n].y;
        sign(x, y);
    }
}
static void plateau(void)
{
    for (int x = px(24); x < px(68); x++)
    {
        int h = px(7) + (int)(12 * sin(x * .022) + 7 * sin(x * .052));
        for (int y = h - 26; y < h; y++)
        {
            int n = at(x, y);
            if (shore[n] < 18)
                continue;
            dot(x, y, cliff(x, y, (h - y) * 16 / 27));
        }
        if (shore[at(x, h)] > 20)
            bar(x, h - 28, 1, 4, day(0x56b448));
    }
    wall(24, 5, 45, 3, 0x401);
    for (int x = 40; x <= 62; x += 22)
    {
        for (int j = 0; j < 11; j++)
        {
            int y = px(5) + j * 5;
            box(px(x) - 15, y, 31, 6, day(0xc7b4ab), day(0x7b6464), 0);
            bar(px(x) - 14, y + 1, 29, 1, day(0xffefc2));
        }
        wall(x, 5, 1, 4, 0x305e);
    }
}
static void decorate(void)
{
    static const Pt seaRocks[] = {
        {3, 4},    {16, 4},   {10, 31}, {5, 36},  {8, 40},  {13, 46}, {26, 45},  {33, 40},
        {31, 47},  {67, 40},  {72, 38}, {82, 45}, {85, 47}, {90, 52}, {101, 37}, {98, 40},
        {101, 25}, {101, 15}, {65, 2},  {5, 32},  {25, 48}, {15, 47}, {30, 42},  {39, 50},
        {58, 49},  {61, 52},  {70, 46}, {79, 40}, {97, 4},  {90, 3},  {102, 27}};
    for (size_t n = 0; n < COUNT(seaRocks); n++)
    {
        Pt a = seaRocks[n];
        rock(px(a.x), px(a.y), 10 + noise(a.x, a.y, 0) % 9, true);
        block(a.x, a.y, 0x401);
    }
    static const Pt beachRocks[] = {{12, 36}, {11, 40}, {14, 42}, {15, 44}, {17, 46}, {22, 45},
                                    {23, 46}, {25, 43}, {10, 39}, {81, 36}, {83, 41}, {85, 42},
                                    {86, 45}, {89, 47}, {90, 50}, {91, 51}, {98, 48}, {96, 50}};
    for (size_t n = 0; n < COUNT(beachRocks); n++)
    {
        Pt a = beachRocks[n];
        rock(px(a.x), px(a.y), 10 + noise(a.x, a.y, 0) % 13, false);
        block(a.x, a.y, 0x401);
    }
    // Lines of flowers grow on the rock terraces and along the avenues.
    for (int j = 4; j < 37; j++)
        for (int i = 16; i < 101; i++)
        {
            uint32_t bit = noise(i, j, 0);
            if (ground[at(px(i), px(j))] != FOREST || (bit % 11 > 1 && shore[at(px(i), px(j))] > 34))
                continue;
            if ((i >= 67 && i <= 85 && j <= 20) || (i >= 85 && i <= 99 && j >= 10 && j <= 16))
                continue;
            if ((j >= 17 && j <= 24) || (j >= 25 && j <= 33 && i >= 14 && i < 60) ||
                (i >= 67 && i <= 96 && j > 12))
                continue;
            if ((i >= 23 && i < 54 && j >= 7) || (i >= 38 && i <= 41 && j < 7) ||
                (i >= 60 && i <= 64 && j < 11))
                continue;
            shrub(px(i), px(j), 9 + bit % 6, bit % 4);
            block(i, j, 0x401);
        }
    static const Pt palms[] = {{20, 11}, {22, 8},  {24, 6},  {35, 5},  {35, 7},  {42, 5},  {46, 7},
                               {50, 5},  {57, 7},  {60, 10}, {64, 8},  {65, 10}, {67, 14}, {86, 9},
                               {88, 8},  {92, 8},  {96, 10}, {98, 16}, {17, 16}, {23, 15}, {36, 6},
                               {53, 16}, {54, 19}, {65, 17}, {86, 14}, {94, 19}, {98, 24}, {11, 28},
                               {15, 27}, {19, 26}, {24, 27}, {27, 27}, {34, 27}, {36, 32}, {39, 36},
                               {9, 33},  {13, 33}, {27, 34}, {32, 34}, {64, 26}, {73, 33}, {68, 25},
                               {73, 25}, {78, 28}, {79, 30}, {80, 24}, {83, 22}, {90, 22}, {98, 31},
                               {95, 34}, {92, 36}, {87, 38}, {84, 38}, {90, 41}, {91, 45}, {97, 48}};
    for (size_t n = 0; n < COUNT(palms); n++)
    {
        Pt a = palms[n];
        palm(a.x, a.y, noise(a.x, a.y, 0) % 2 + 1, noise(a.y, a.x, 0) % 2 ? 1 : -1);
    }
    static const int hedge[] = {19, 20, 21, 22, 23, 26, 27, 28, 34, 35, 36, 37};
    for (size_t i = 0; i < COUNT(hedge); i++)
    {
        int x = hedge[i];
        shrub(px(x), px(25), 11, 1 + x % 3);
        block(x, 25, 0x401);
    }
    for (int x = 67; x <= 81; x++)
        if (x < 74 || x > 78)
        {
            shrub(px(x), px(18), 10, 1 + x % 3);
            block(x, 18, 0x401);
        }
    static const Pt lamps[] = {{45, 36}, {49, 36}, {13, 21}, {18, 21}, {28, 20}, {32, 20},
                               {42, 20}, {48, 20}, {55, 21}, {63, 21}, {73, 19}, {79, 19},
                               {68, 31}, {72, 31}, {85, 31}, {91, 31}, {97, 49}, {91, 49},
                               {16, 39}, {26, 39}, {30, 32}, {95, 17}};
    for (size_t n = 0; n < COUNT(lamps); n++)
    {
        int x = lamps[n].x, y = lamps[n].y;
        lamp(px(x), px(y) + 6, 24);
        block(x, y, 0x401);
    }
    static const Pt banners[] = {{32, 25}, {25, 31}, {33, 35}, {50, 36}, {79, 21}, {91, 38}};
    for (size_t n = 0; n < COUNT(banners); n++)
    {
        int x = banners[n].x, y = banners[n].y;
        bunting(px(x), px(y), 5, 0);
        block(x, y, 0x401);
        block(x + 5, y, 0x401);
    }
}

// Shaded east overlook. It is an open terrace, with a bench and a lookout.
static void belvedere(void)
{
    int x = px(92), y = px(15);
    for (int i = -65; i < 65; i += 8)
    {
        box(x + i, y - 46, 9, 55, day(0xe4ac62), day(0x885042), 0);
        bar(x + i + 1, y - 45, 1, 53, day(0xffdf8b));
    }
    for (int i = -1; i <= 1; i += 2)
    {
        int u = x + i * 55;
        box(u - 4, y - 59, 9, 65, day(0x965649), day(ink), 1);
        bar(u - 2, y - 59, 2, 63, day(0xffba77));
        lamp(u, y - 5, 28);
        box(x + (i == -1 ? -44 : 17), y - 17, 28, 8, day(0x9b5842), day(ink), 1);
        bar(x + (i == -1 ? -43 : 18), y - 16, 26, 2, day(0xffbc6f));
    }
    box(x - 62, y - 49, 125, 10, day(0xa66541), day(ink), 1);
    bar(x - 58, y - 43, 117, 2, day(0xffdb79));
    for (int i = -69; i <= 69; i++)
    {
        int h = 38 - abs(i) * abs(i) / 190;
        Color c = day((i + 69) % 6 == 0 ? 0xa1aabc : (i + 69) % 6 < 3 ? 0x51638b : 0x343e63);
        bar(x + i, y - 49 - h, 1, h + 1, day(ink));
        bar(x + i, y - 47 - h, 1, h - 2, c);
    }
    box(x - 24, y - 92, 49, 7, day(0x4b5573), day(ink), 1);
    bar(x - 22, y - 91, 45, 1, day(0xcbd8f4));
    box(x - 71, y - 51, 143, 6, day(0x4b5573), day(ink), 2);
    bar(x - 67, y - 50, 135, 1, day(0xa2b6da));
    wall(88, 10, 9, 5, 0x401);
    wall(89, 15, 7, 2, 0x305e);
    block(89, 15, 0x401);
    block(95, 15, 0x401);
    if (moon)
        glow(x, y - 19, 71, 35, 0xffbc45, 116);
}
static void garlands(void)
{
    // The public square is deliberately brighter than the paths at night.
    for (int i = 0; i < 28; i++)
    {
        int x = px(20 + i), y = px(24) + (int)(4 * sin(i * .63));
        if ((i > 2 && i < 8) || (i > 10 && i < 14) || (i > 17 && i < 22))
            flower(x, y, 2 + i % 3);
    }
    static const Pt flowerBeds[] = {{6, 37}, {27, 40}, {58, 40}, {74, 38}, {91, 48}, {36, 41}, {55, 37}};
    for (size_t n = 0; n < COUNT(flowerBeds); n++)
    {
        int a = flowerBeds[n].x, b = flowerBeds[n].y;
        if (ground[at(px(a), px(b))] == SEA)
            continue;
        flower(px(a), px(b), a % 3);
    }
    if (!moon)
        return;
    static const Pt poolsOfLight[] = {{19, 21}, {30, 21}, {45, 21}, {76, 18}, {88, 30},
                                      {70, 31}, {28, 21}, {31, 22}, {43, 33}, {50, 33},
                                      {45, 38}, {49, 38}, {21, 38}, {14, 36}, {29, 37}};
    for (size_t n = 0; n < COUNT(poolsOfLight); n++)
    {
        int a = poolsOfLight[n].x, b = poolsOfLight[n].y;
        glow(px(a), px(b) + 6, 50, 27, 0xffcb56, 119);
    }
}
