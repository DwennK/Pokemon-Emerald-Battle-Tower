#pragma once
#include "garden.h"

static const int bob[8] = {0, -1, -2, -1, 0, 1, 2, 1};
static void jet(int x, int y, int h, Color accent, int phase, int lean)
{
    int k = (phase + frame) & 7;
    h += bob[k] * 2;
    if (moon)
        glow(x, y - h / 2, 15, h, accent, 124);
    ring(x, y, 6 + k / 2, 2 + k / 4, accent, 1);
    oval(x, y, 5, 2, white, 256);
    for (int i = -2; i <= 2; i++)
    {
        int a = x + i;
        curve(a, y, a + lean / 2, y - h / 2 - 4, x + lean, y - h, i ? accent : white, 2);
    }
    for (int s = 1; s >= -1; s -= 2)
    {
        curve(x + lean, y - h + 2, x + lean + 5 * s, y - h - 5, x + lean + 7 * s, y - h + 6, accent, 2);
        dot(x + lean + 2 * s, y - h - 1, white);
        for (int i = 0; i < 3; i++)
        {
            int step = (k + i * 3) & 7;
            oval(x + lean + s * (7 + step / 2), y - h + 5 + step * step / 3, 1, 1,
                 i == 0 ? white : accent, 256);
        }
    }
    bar(x + lean, y - h + 3, 1, 6, white);
}
static void ferry(void)
{
    // The hull, portholes and wake are one articulated tile animation, not
    // field sprites. Water at the base moves in counterphase with the bow.
    int x = px(dockX) - 10, y = px(44) + bob[frame];
    Color dark = tone(0x243267, 0x0c1538);
    Color blue = tone(0x487ff1, 0x315cdc);
    Color mid = tone(0x2960ce, 0x243ba1);
    Color aqua = tone(0x7fc8ff, 0x64c5ff);
    Color belly = tone(0xf9f7ff, 0xc6cdfa), shadow = tone(0xc6c8ee, 0x818adc);
    oval(x, y + 25, 107, 12, tone(0x1b5fbd, 0x061345), 256);
    ring(x, px(44) + 24, 105 + frame, 13, tone(0x5fd7ff, 0x1c85ea), 1);
    for (int i = 0; i < 31; i++)
    {
        int a = (i * 23 + 2 * frame) % 212 - 106;
        bar(x + a, y + 31 + (102 - abs(a)) / 20 + noise(i, 1, 0) % 5, 3 + noise(i, 0, 0) % 6, 1, aqua);
    }
    // Forked blue tail.
    for (int s = 1; s >= -1; s -= 2)
    {
        int v = y - 12 + 2 * bob[(frame + 6) % 8];
        {
            const Pt points[] = {{x + 73, y - 4},       {x + 99, v + 3 * s},  {x + 112, v + 12 * s},
                                 {x + 133, v + 12 * s}, {x + 120, v - 1 * s}, {x + 100, v - 3 * s},
                                 {x + 91, y + 8}};
            polygon(points, COUNT(points), dark);
        }
        {
            const Pt points[] = {{x + 76, y - 3},       {x + 99, v + 2 * s}, {x + 112, v + 10 * s},
                                 {x + 129, v + 10 * s}, {x + 119, v},        {x + 99, v - 1 * s},
                                 {x + 90, y + 6}};
            polygon(points, COUNT(points), blue);
        }
        line(x + 112, v + 9 * s, x + 126, v + 9 * s, aqua, 1);
    }
    // Rounded bow, arched deck and gently rising stern.
    for (int i = -108; i <= 97; i++)
    {
        double r = i < -60 ? (i + 60) / 48. : i > 54 ? (i - 54) / 43. : 0.;
        double edge = sqrt(fmax(0., 1 - r * r));
        int a = x + i;
        int top = y + 1 - (int)((28 + 12 * exp(-pow((i + 54) / 33., 2))) * edge) + i / 20;
        int water = y + 1 + (int)((29 - i * .028) * edge);
        int lip = min(water, max(top + 2, y + 2 + (int)(3 * sin((i + 56) * .028))));
        bar(a, top - 1, 1, water - top + 3, dark);
        if (top + 3 < water)
        {
            bar(a, top + 1, 1, lip - top, blue);
            if (top + 5 < lip)
                bar(a, top + 1, 1, 2, aqua);
            bar(a, lip - 1, 1, 2, mid);
            bar(a, lip + 1, 1, water - lip - 1, belly);
            bar(a, water - 4, 1, 4, shadow);
            if (water > lip + 14)
                dot(a, water - 8, shadow);
        }
    }
    for (int i = 0; i < 5; i++)
    {
        int a = x - 102 + i * 9;
        curve(a, y + 1, a + 2, y + 15, x - 86 + i * 13, y + 23 + i * 2, shadow, 2);
    }
    oval(x - 76, y - 27, 12, 4, aqua, 256);
    oval(x - 64, y - 31, 4, 2, aqua, 256);
    if (frame != 7)
        curve(x - 59, y - 12, x - 54, y - 22, x - 49, y - 12, dark, 3);
    else
        line(x - 58, y - 13, x - 50, y - 13, dark, 2);
    box(x - 24, y - 11, 97, 13, mid, dark, 3);
    bar(x - 20, y - 10, 89, 1, aqua);
    for (int i = 0; i < 9; i++)
    {
        int a = x - 17 + 10 * i;
        box(a, y - 8, 8, 9, tone(0x8ae8ff, lit), dark, 1);
        bar(a + 1, y - 7, 2, 5, white);
        dot(a + 3, y - 7, white);
        if (moon)
            glow(a + 4, y - 5, 9, 9, lit, 98);
    }
    for (int i = -1; i <= 2; i++)
    {
        int a = x + 13 + 15 * i;
        box(a, y + 11, 8, 8, tone(0x86eaff, lit), mid, 1);
        dot(a + 2, y + 13, white);
    }
    box(x - 5, y - 38, 35, 14, belly, dark, 3);
    box(x - 8, y - 40, 41, 5, blue, dark, 1);
    for (int i = -1; i <= 1; i++)
        box(x + 10 + i * 10, y - 35, 8, 6, tone(aqua, lit), mid, 1);
    box(x + 35, y - 37, 16, 13, belly, dark, 2);
    bar(x + 36, y - 36, 14, 3, mid);
    for (int s = 1; s >= -1; s -= 2)
    {
        curve(x + 42, y - 39, x + 42, y - 60, x + 43 + 17 * s, y - 51, aqua, 4);
        curve(x + 42, y - 39, x + 42, y - 60, x + 43 + 17 * s, y - 51, white, 2);
        for (int i = 0; i < 4; i++)
        {
            int k = (frame + 2 * i) & 7;
            oval(x + 42 + s * (16 + k), y - 52 + k * k / 3, 1, 2, white, 256);
        }
    }
    if (moon)
        glow(x + 6, y - 29, 30, 14, lit, 58);
    for (int i = 0; i < 6; i++)
    {
        int j = px(40) + i * 4;
        box(x - 1, j, 22, 5, day(0xe59b4a), day(0x673e47), 0);
        bar(x, j + 1, 20, 1, day(0xffda8e));
    }
}
static void fountain(void)
{
    int x = px(hub), y = px(basin);
    for (int i = 0; i < 36; i++)
    {
        double t = 2 * pi * i / 36;
        if (fabs(cos(t)) < .20)
            continue;
        int a = x + lround(cos(t) * 126), b = y + lround(sin(t) * 62);
        shrub(a, b, 13, 1 + i % 3);
        block(a / 16, b / 16, 0x401);
    }
    oval(x + 3, y + 11, 117, 53, day(0x505770), 110);
    oval(x, y + 8, 114, 52, day(0x454c78), 256);
    oval(x, y + 6, 112, 51, day(0x8994bf), 256);
    oval(x, y + 2, 112, 51, day(0xc4d2ea), 256);
    oval(x, y, 112, 50, day(0xfaf9f7), 256);
    for (int i = 0; i < 48; i++)
    {
        double t = pi * i / 24;
        int a = x + (int)(113 * cos(t)), b = y + (int)(51 * sin(t));
        line(x + (int)(99 * cos(t)), y + (int)(43 * sin(t)), a, b, day(0x919dc2), 1);
        if (i < 24)
            bar(a, b, 1, 7, day(0x616995));
    }
    oval(x, y, 103, 44, tone(0x4c68bd, 0x282c86), 256);
    oval(x, y + 2, 101, 42, tone(0x4596ed, 0x174fc2), 256);
    oval(x, y + 5, 99, 38, tone(0x78ceff, 0x1677de), 256);
    for (int j = -37; j <= 38; j++)
        for (int i = -96; i <= 96; i++)
        {
            if (i * i / 9300. + (j - 5) * (j - 5) / 1410. > .99)
                continue;
            int p = (int)(4 * cos(i * .17)) + j * 2 + i / 3;
            if ((p & 15) == 0 && (i + j) % 13 < 4)
                bar(x + i, y + j, 3, 1, tone(0xc5efff, 0x468def));
        }
    for (int i = 0; i < 3; i++)
    {
        int rad = 70 - i * 8;
        ring(x, y, rad, rad / 2, tone(0xabf1ff, 0x3189ea), 1);
    }
    for (int s = -1; s <= 1; s += 2)
    {
        int a = x + 79 * s, b = y - 5;
        jet(a, b, 32, tone(0xa4f4ff, 0x3bfff7), s + 1, 0);
    }
    // Carved plinth and coiled tail. The statue is the owner's Milotic
    // front pose, using the species' native 4 bpp sheet without replacing it.
    oval(x + 1, y + 3, 52, 25, day(0x404779), 256);
    oval(x, y + 1, 50, 24, day(0xae6980), 256);
    oval(x, y - 3, 50, 23, day(0xffca94), 256);
    oval(x, y - 5, 47, 21, day(0xffebc2), 256);
    oval(x, y - 7, 39, 16, day(0xae7775), 256);
    glow(x, y - 8, 55, 37, 0xffedb7, 110);
    drawMon(&milotic, x, y - 50, 110, true, true);
    for (int i = -1; i <= 1; i++)
    {
        int a = x + i * 54, b = y + (i == 0 ? 37 : 26);
        jet(a, b, i == 0 ? 26 : 32, i == 0 ? tone(0x86f6ff, 0x52fffd) : tone(0x9de9ff, 0xf69dff),
            2 * i + 2, 0);
    }
    for (int i = -8; i <= 8; i++)
        for (int j = -4; j <= 4; j++)
            if (i * i / 71. + j * j / 19. < 1.)
                block(hub + i, basin + j, 0x401);
    wall(hub - 2, basin - 5, 5, 2, 0x401);
    for (int j = 0; j < 3; j++)
        box(x - 23, y + 48 + j * 5, 47, 6, day(0xeaf3ff), day(0x6b79a0), 0);
    for (int s = -1; s <= 1; s += 2)
        lamp(x + s * 31, y + 60, 11);
    for (int j = 0; j < 30; j++)
    {
        int t = (j * 7 + frame * 3) % 113;
        if ((j + frame) % 5 == 1)
            shine(x - 80 + t * 3 / 2, y + 22 + j % 18, white, 1);
    }
}
static void parasol(int a, int b, int color)
{
    int x = px(a), y = px(b);
    oval(x + 5, y + 5, 21, 8, day(0x8b565d), 105);
    post(x, y, 34);
    oval(x, y - 4, 13, 6, day(0x80503f), 256);
    oval(x, y - 6, 13, 6, day(0xffce72), 256);
    for (int i = -1; i <= 1; i += 2)
    {
        oval(x + 16 * i, y + 6, 6, 4, day(0x80503f), 256);
        oval(x + 16 * i, y + 4, 6, 4, day(0xe59347), 256);
    }
    oval(x, y - 29, 25, 13, day(ink), 256);
    for (int j = -12; j <= 11; j++)
        for (int i = -24; i <= 24; i++)
        {
            if (i * i / 576. + j * j / 144. > 1.)
                continue;
            double t = atan2((j + 5) * 2., i) + pi;
            Color c = ((int)(t * 6 / pi) & 1) ? 0xfffaeb : color;
            if (j > 4)
                c = mix(c, 0x743c61, 72);
            dot(x + i, y - 29 + j, day(c));
        }
    oval(x, y - 36, 3, 2, day(0xffde61), 256);
    wall(a - 1, b - 1, 3, 2, 0x401);
}
static void barStage(void)
{
    int x = px(21), y = px(37);
    Color brown = day(0x733843);
    oval(x + 3, y - 3, 69, 22, day(0x6c3b4b), 80);
    for (int i = -3; i <= 3; i++)
    {
        box(x + i * 19 - 6, y - 57, 13, 52, day(0x964735), brown, 2);
        bar(x + i * 19 - 5, y - 53, 3, 46, day(0xe38e3f));
        if (i < 3)
            box(x + i * 19 + 6, y - 52, 8, 44, tone(0x5c3747, 0xffb436), brown, 0);
    }
    oval(x, y - 6, 60, 16, brown, 256);
    oval(x, y - 8, 59, 14, day(0xdb7136), 256);
    oval(x, y - 17, 60, 16, brown, 256);
    oval(x, y - 18, 59, 14, tone(0xffba42, 0xffd439), 256);
    for (int i = -3; i <= 3; i++)
    {
        int u = x + i * 16, v = y - 11 - i * i;
        box(u - 5, v, 10, 9, day(0xbc5332), brown, 2);
        bar(u - 3, v + 1, 6, 2, day(0xffb458));
        if (i % 2)
            box(u - 3, v - 8, 7, 7, day(0xe2f0f1), brown, 1);
    }
    for (int i = -2; i <= 2; i++)
    {
        int u = x + i * 22, v = y + 9 - i * i;
        post(u, v + 5, 7);
        oval(u, v - 2, 8, 4, brown, 256);
        oval(u, v - 4, 7, 4, day(0xff7250), 256);
    }
    oval(x, y - 55, 66, 30, day(ink), 256);
    oval(x, y - 56, 65, 28, day(0xffbb24), 256);
    oval(x, y - 62, 62, 26, day(0xffed5f), 256);
    for (int i = -61; i <= 61; i++)
    {
        int j = abs(abs(i) % 20 - 10);
        bar(x + i, y - 58 + j, 1, 6, day(0xffb325));
        bar(x + i, y - 62 + j, 1, 4, day(0xfffacc));
    }
    for (int i = -1; i <= 1; i += 2)
    {
        oval(x + 14 * i, y - 67, 6, 6, day(ink), 256);
        oval(x + 14 * i, y - 67, 5, 5, white, 256);
        oval(x + 14 * i, y - 67, 2, 4, day(ink), 256);
    }
    oval(x, y - 47, 19, 13, brown, 256);
    oval(x, y - 45, 15, 10, day(0xb03f46), 256);
    oval(x, y - 42, 11, 5, day(0xff7272), 256);
    curve(x - 20, y - 56, x, y - 45, x + 20, y - 56, brown, 4);
    curve(x - 20, y - 57, x, y - 48, x + 20, y - 57, day(0xff9b31), 3);
    // Curved lily-pad brim with a zigzag woven band.
    oval(x, y - 81, 83, 16, day(0x254831), 256);
    oval(x, y - 84, 82, 15, day(0x3e9940), 256);
    oval(x, y - 97, 32, 27, day(ink), 256);
    oval(x, y - 97, 30, 25, day(0x2a9f47), 256);
    {
        const Pt points[] = {{x - 26, y - 108}, {x, y - 88},  {x + 26, y - 108},
                             {x + 20, y - 116}, {x, y - 101}, {x - 18, y - 117}};
        polygon(points, COUNT(points), day(0xffde37));
    }
    for (int i = -80; i <= 80; i++)
    {
        int z = abs(i % 20), j = min(z, 20 - z), d = i * i / 620;
        int v = y - 103 + d - j;
        bar(x + i, v, 1, 22 + j, day(0x23684c));
        bar(x + i, v + 2, 1, 17 + j, day(0x83cc48));
        bar(x + i, v + 3, 1, 3, day(0xc5ed4a));
        bar(x + i, v + 10, 1, 3, day(0xf7ff8b));
    }
    for (int s = -1; s <= 1; s += 2)
    {
        oval(x + 15 * s, y - 66, 6, 6, day(ink), 256);
        oval(x + 15 * s, y - 66, 5, 5, white, 256);
        oval(x + 15 * s, y - 66, 2, 4, day(ink), 256);
        dot(x + 15 * s, y - 68, white);
    }
    wall(17, 31, 9, 7, 0x401);
    for (int i = -1; i <= 1; i += 2)
        lamp(x + 66 * i, y, 28);
    if (moon)
        glow(x, y - 13, 75, 43, lit, 75);
    parasol(14, 36, red);
    parasol(29, 37, red);
    parasol(15, 40, 0x57b6e6);
    for (int i = -1; i <= 1; i++)
    {
        int a = px(15) + i * 5;
        bar(a, px(43), 5, 33 + (i + 1) * 2, day(i ? 0xe54d58 : 0xffdf75));
    }
    for (int i = 0; i < 6; i++)
    {
        int a = px(17) + i * 21, b = px(43) + noise(i, 2, 0) % 24;
        for (int j = 0; j < 5; j++)
            line(a, b, a + lround(5 * sin(j * pi * .4)), b - lround(5 * cos(j * pi * .4)), day(0xe67550),
                 2);
        dot(a, b, day(0xffed86));
    }
}

static void sparring(void)
{
    int x = px(dojo), y = px(29);
    Color border = day(0x6a3749);
    // Open hands at either end of the Hariyama dojo, palms facing the beach.
    for (int s = -1; s <= 1; s += 2)
    {
        int a = x + 97 * s, b = y - 43;
        for (int j = 0; j < 2; j++)
        {
            Color c = j ? day(0xffaa66) : border;
            int e = j ? 0 : 2;
            oval(a, b, 28 + e, 23 + e, c, 256);
            for (int i = -1; i <= 1; i++)
            {
                int u = a + 16 * s * i;
                int v = b - 40 + 5 * i * i;
                line(u, b - 5, u + s * (i * 5 + 5), v, c, 15 + e * 2);
                oval(u + s * (i * 5 + 5), v, 7 + e, 8 + e, c, 256);
            }
            line(a - 13 * s, b + 4, a - 36 * s, b - 17, c, 16 + 2 * e);
            oval(a - 36 * s, b - 17, 8 + e, 8 + e, c, 256);
        }
        for (int i = -1; i <= 1; i += 2)
        {
            line(a + s * i * 9, b - 18, a + s * (i * 10 + 6), b - 35, day(0xcf6841), 2);
            line(a + s * (i * 16 + 4), b - 37, a + s * (i * 16 + 6), b - 40, day(0xffdb98), 2);
        }
        curve(a - 28 * s, b - 9, a - 10 * s, b - 6, a - 10 * s, b + 8, day(0xd27247), 2);
        curve(a - 21 * s, b + 11, a, b + 26, a + 20 * s, b + 11, day(0xe07e49), 3);
        box(a - 16, b + 19, 33, 12, day(0x284f8b), day(ink), 2);
        bar(a - 14, b + 22, 29, 3, day(0x7389db));
        wall((a / 16) - 1, 24, 3, 6, 0x401);
    }
    oval(x, y - 54, 19, 16, day(ink), 256);
    oval(x, y - 55, 17, 15, day(0xcc7931), 256);
    oval(x, y - 56, 15, 13, day(0xffdd64), 256);
    oval(x, y - 56, 11, 10, day(0xc2742a), 256);
    oval(x, y - 56, 9, 8, day(0xffbb35), 256);
    line(x - 5, y - 61, x + 1, y - 62, day(0xfff592), 2);
    int b = px(33);
    oval(x, b, 101, 37, day(0xb17648), 256);
    oval(x, b - 1, 99, 35, day(0xf6c179), 256);
    for (int i = 0; i < 660; i++)
    {
        int u = (int)(noise(i, 8, 0) % 193) - 96, v = (int)(noise(i, 3, 0) % 61) - 30;
        if (u * u / 9600. + v * v / 1180. < 1)
            bar(x + u, b + v, 2, 1, day(i % 2 ? 0xe5a368 : 0xffdc90));
    }
    ring(x, b, 78, 28, day(0xfff8ca), 2);
    ring(x, b, 23, 10, day(0xfff8ca), 2);
    bar(x - 3, b - 5, 1, 10, day(0xfff8ca));
    bar(x + 3, b - 5, 1, 10, day(0xfff8ca));
    wall(82, 32, 13, 3, 0x305e);
    if (moon)
        glow(x, b, 109, 44, 0xffb749, 150);
    for (int i = -6; i <= 6; i++)
        if (i != 0)
        {
            int t = x + i * 16;
            box(t - 7, b + 36, 15, 6, day(0xe2ae6a), day(0x783f38), 1);
            post(t - 7, b + 41, 17);
            block(88 + i, 35, 0x401);
        }
    for (int s = -1; s <= 1; s += 2)
    {
        box(x + s * 104 - 7, b - 42, 15, 43, day(0x3b598a), day(ink), 1);
        bar(x + s * 104, b - 39, 2, 32, day(0xfad468));
        oval(x + s * 104, b - 25, 5, 5, day(0xffda61), 256);
    }
}
static void lighthouse(void)
{
    int x = px(94), y = px(48) + 4;
    oval(x, y + 2, 46, 15, day(0x715056), 130);
    oval(x, y - 2, 39, 16, day(0x797b92), 256);
    oval(x, y - 6, 37, 15, day(0xd9c0b8), 256);
    for (int j = 0; j < 85; j++)
    {
        int w = 26 - j / 7;
        Color c = j < 9 || (j > 24 && j < 37) || (j > 52 && j < 65) ? 0x354570 : 0xffc42e;
        bar(x - w - 2, y - j, w * 2 + 5, 1, day(ink));
        bar(x - w, y - j, w * 2, 1, day(c));
        bar(x - w + 3, y - j, 6, 1, day(mix(c, white, 70)));
        bar(x + w - 7, y - j, 7, 1, day(mix(c, ink, 66)));
    }
    box(x - 14, y - 24, 29, 23, day(0xd6ddf0), day(ink), 2);
    box(x - 9, y - 21, 19, 20, tone(0xc94d51, 0xe88346), day(ink), 1);
    bar(x - 6, y - 18, 13, 7, tone(0x9bddf5, 0xfff595));
    bar(x, y - 17, 1, 15, day(0x824151));
    bar(x - 4, y - 7, 2, 2, white);
    box(x - 5, y - 62, 10, 11, tone(0x72c6fc, lit), day(ink), 2);
    for (int s = -1; s <= 1; s += 2)
    {
        int a = x + 22 * s;
        line(x + 10 * s, y - 82, x + 29 * s, y - 96, day(ink), 12);
        line(x + 11 * s, y - 83, x + 29 * s, y - 96, day(0xffca36), 8);
        oval(a + 7 * s, y - 96, 7, 8, day(ink), 256);
        oval(a + 6 * s, y - 97, 5, 5, day(0x43496a), 256);
        line(x + 18 * s, y - 94, x + 24 * s, y - 86, day(ink), 5);
    }
    oval(x, y - 83, 21, 19, day(ink), 256);
    oval(x, y - 84, 19, 17, day(0xffcc36), 256);
    for (int s = -1; s <= 1; s += 2)
        oval(x + 8 * s, y - 85, 2, 4, day(ink), 256);
    curve(x - 4, y - 80, x, y - 76, x + 4, y - 80, day(ink), 1);
    box(x - 16, y - 106, 33, 9, day(0x333c66), day(ink), 2);
    bar(x - 12, y - 105, 25, 2, day(0xdfdff2));
    oval(x, y - 115, 14, 14, day(ink), 256);
    oval(x, y - 116, 13, 13, day(0xffda69), 256);
    oval(x, y - 116, 11, 11, day(0xc2324f), 256);
    oval(x - 1, y - 118, 9, 8, 0xff4c41, 256);
    oval(x - 3, y - 121, 5, 3, white, 256);
    if (moon)
    {
        glow(x, y - 116, 45, 46, 0xff392e, 153);
        glow(x, y - 116, 26, 25, 0xffd646, 165);
        ring(x, y - 116, 11, 11, 0xfffdb5, 2);
        glow(x, y - 6, 36, 22, 0xffb637, 111);
    }
    for (int i = -3; i <= 3; i++)
        if (i)
        {
            int a = x + i * 15, b = y + 12 - i * i * 3;
            post(a, b, 15);
            if (abs(i) > 1)
                curve(a, b - 13, a - (i > 0 ? 8 : -8), b, a - (i > 0 ? 15 : -15), b + abs(i) * 5 - 17,
                      day(0xffe4b1), 2);
        }
    wall(93, 42, 3, 7, 0x401);
    block(94, 48, 0x403);
    wall(93, 49, 3, 2, 0x305e);
    if (moon)
        glow(x, y - 87, 45, 44, 0xffae34, 104);
}
static void beam(void)
{
    if (!moon)
        return;
    int a = px(94), b = px(48) - 112;
    int rise[] = {-3, 0, 3, 5, 7, 5, 3, 0};
    for (int i = 7; i < 211; i++)
    {
        int h = 2 + i / 11, t = b + rise[frame] * i / 13;
        for (int j = -h; j <= h; j++)
        {
            int strength = 155 * (211 - i) / 211;
            if (abs(j) > h - 3)
                strength /= 2;
            dab(a - i, t + j, 0xffeb84, strength);
        }
    }
}
static void music(int a, int b, int t)
{
    Color c = (t & 1) ? tone(0xdc3967, 0xff9fde) : tone(0x3353b5, 0x90f2ff);
    oval(a, b, 3, 2, day(ink), 256);
    oval(a, b - 1, 2, 1, c, 256);
    bar(a + 2, b - 10, 2, 10, c);
    line(a + 3, b - 10, a + 7, b - 8, c, 2);
}
static void show(void)
{
    sparring();
    for (int i = -1; i <= 1; i += 2)
    {
        int x = px(88) + i * (41 + bob[frame] * 3), y = px(33);
        oval(x, y + 3, 15, 4, day(0xb4745c), 256);
        if (i < 0)
            drawMon(&machop, x, y - 13 + bob[frame], 47, true, false);
        else
            drawMon(&makuhita, x, y - 12 - bob[frame], 43, false, false);
        if (!frame)
            shine(x - 14 * i, y - 9, cream, 3);
        wall(x / 16 - 1, 33, 3, 1, 0x401);
        int a = px(21) + i * 21, b = px(40);
        oval(a, b + 3, 9, 2, day(0xba7a51), 256);
        drawMon(&bellossom, a + i * bob[frame], b - 10 - abs(bob[frame]) * 3, 46,
                (frame / 2 + i + 1) % 2, false);
        block(a / 16, 40, 0x401);
        music(a + i * 16, b - 23 - 2 * ((frame + (i + 1)) % 6), frame / 4);
    }
    // A short, repeating flight over the port and the flower gardens.
    for (int i = 0; i < 3; i++)
    {
        int x = px(40 + i * 6) + 5 * bob[(frame + 2 * i) & 7];
        int y = px(36) - 9 + i * 9 + 2 * bob[(frame + i * 2) & 7];
        oval(x, y + 7, 8, 2, day(0x17396f), 65);
        drawMon(&wingull, x, y - 10, 29, ((frame + 2 * i) & 7) < 4, false);
    }
    drawMon(&lotad, px(56) + bob[frame], px(15), 35, false, false);
    drawMon(&azurill, px(35), px(26) - 7 + 2 * bob[frame], 34, false, false);
    block(35, 26, 0x401);
    if (moon)
    {
        for (int i = 0; i < 28; i++)
        {
            int a = px(4) + noise(i, 7, 0) % 126 + 2 * bob[(frame + i) & 7];
            int b = px(9) + noise(i, 12, 0) % 219 + bob[(frame + 3 * i) & 7];
            int value = 135 + 40 * bob[(frame + i) & 7];
            if (abs(a - px(8)) < 32 && b >= px(12) && b <= px(20))
                continue;
            glow(a, b, 9, 8, 0xf6ff5d, value);
            if (value > 130)
                shine(a, b, 0xe8ff99, 1);
        }
    }
}
