#pragma once
#include <png.h>

// Offline artwork. The only data used by the GBA are the normal coastal banks.
// x and y anchor the stairs at the bottom of each original warp cell.
enum Pavilion { SKY, MINE, GROTTO };
typedef struct
{
    const char *path;
    int x, y, w, h;
} Facade;
static const Facade facades[] = {
    [SKY] = {"tools/coast/art/rayquaza.png", 1144, 31, 161, 257},
    [MINE] = {"tools/coast/art/steelix.png", 608, 192, 240, 144},
    [GROTTO] = {"tools/coast/art/gyarados.png", 1072, 384, 192, 112},
};

static Color nightInk(enum Pavilion id, Color c)
{
    int r = rr(c), g = gg(c), b = bb(c);
    if (id == SKY)
    {
        if (r > 182 && g > 148 && b < 105)
            return mix(c, 0xffe570, 105);
        if (r > 205 && g < 120)
            return mix(c, red, 85);
        if (g > r + 36 && g > b + 26)
            return mix(dusk(c), 0x28dfa5, g / 3);
    }
    if (id == MINE && r > 185 && g < 90 && b < 120)
        return red;
    if (id == GROTTO && b > r + 60 && g > r + 56)
        return mix(dusk(c), c, 85);
    return dusk(c);
}

static void facade(enum Pavilion id)
{
    const Facade *f = &facades[id];
    png_image image = {.version = PNG_IMAGE_VERSION};
    if (!png_image_begin_read_from_file(&image, f->path)
        || image.width != (unsigned)f->w || image.height != (unsigned)f->h)
        fail("Invalid pavilion sprite", f->path);
    image.format = PNG_FORMAT_RGBA;
    byte8 *pixels = malloc(PNG_IMAGE_SIZE(image));
    if (!pixels || !png_image_finish_read(&image, NULL, pixels, 0, NULL))
        fail("Cannot decode pavilion sprite", f->path);
    // A single cast shadow follows the silhouette, including the tail.
    for (int y = 0; y < f->h - 7; y++)
        for (int x = 0; x < f->w; x++)
            if (pixels[4 * (x + y * f->w) + 3] >= 128)
                dab(f->x + x + 3, f->y + y + 7, day(0x102448), 110);
    for (int y = 0; y < f->h; y++)
        for (int x = 0; x < f->w; x++)
        {
            const byte8 *p = pixels + 4 * (x + y * f->w);
            if (p[3] < 128)
                continue;
            Color c = rgb(p[0], p[1], p[2]);
            dot(f->x + x, f->y + y, moon ? nightInk(id, c) : c);
            ground[at(f->x + x, f->y + y)] = GARDEN;
        }
    png_image_free(&image);
    free(pixels);
}

static void pavilions(void)
{
    // Narrow paths up both sides let the player see the crown and tail
    // even though the monument is taller than the GBA screen.
    for (int side = -1; side <= 1; side += 2)
    {
        int lane = tower + 6 * side;
        for (int j = 0; j < 9; j++)
            shrub(px(lane + 2 * side), px(9 + j), 14, j % 3 == 1 ? 2 : 0);
        for (int row = 7; row <= 17; row++)
        {
            int y = row * 16;
            if (shore[at(px(lane), y)] < 18)
                continue;
            block(lane, row, 0x305e);
            for (int i = 0; i < 2; i++)
            {
                int x = px(lane) - 10 + (row % 2 ? 2 : 0);
                box(x, y + 8 * i, 20, 8, day(0xe0c299), day(0xc6ab92), 1);
                bar(x + 2, y + 8 * i + 1, 16, 1, day(0xffe5b9));
            }
            if (row % 3 == 2)
                shrub(px(lane + side), y + 8, 11, row);
        }
        // Two tiles across, stopping at the cliff.
        block(lane, 17, 0x305e);
        for (int row = 8; row <= 17; row++)
            block(lane - side, row, 0x305e);
        lamp(px(lane + side), px(14), 23);
        for (int j = 0; j < 5; j++)
            shrub(px(tower + 4 * side), px(13 + j), 12, j == 4 ? 1 : 0);
        for (int j = 0; j < 3; j++)
            shrub(px(tower + (1 + j) * side), px(17), 12, 2);
        // The foreclaws rest on a pair of stepped stone plinths.
        int x = px(tower) + side * 58;
        box(x - 21, 225, 43, 31, day(0x855269), day(0x41354c), 5);
        box(x - 20, 224, 41, 29, day(0xcc8166), day(0x724456), 5);
        for (int i = -1; i <= 1; i++)
        {
            box(x + 12 * i - 6, 243, 13, 10, day(0xe4a372), day(0x904a52), 1);
            bar(x + 12 * i - 5, 249, 10, 2, day(0xfdd587));
        }
        box(x - 21, 221, 43, 26, day(0xfae3ab), day(0x754555), 5);
        box(x - 20, 221, 41, 23, day(0xe7b88c), day(0xfff9cf), 5);
    }
    oval(px(tower), 270, 32, 14, day(0x263357), 100);
    oval(px(45), 316, 118, 16, day(0x483244), 92);
    oval(px(73), 478, 88, 12, day(0x47284c), 105);
    facade(SKY);
    facade(MINE);
    facade(GROTTO);
    if (moon)
    {
        glow(px(tower), 278, 29, 18, 0xff9931, 105);
        glow(px(45), 328, 23, 15, 0xff9931, 115);
        glow(px(70), 488, 18, 11, 0xffbe46, 125);
    }
}

static void pavilionLights(void)
{
    const Facade *f = &facades[GROTTO];
    // Flow between the ledge and the foot of the falls. Each streak
    // crosses the 24-pixel drop once during the existing eight phases.
    for (int i = 0; i < 5; i++)
    {
        int x = f->x + 130 + i * 3;
        int y = f->y + 65 + (frame * 3 + i * 7) % 24;
        for (int j = 0; j < 4; j++)
            dab(x, y + j, 0xeeffff, 90 + j * 46);
    }
    if (frame % 2 == 0)
        shine(f->x + 129 + 2 * frame, f->y + 92, 0x8df7ff, 1);
    // Lamp light from the mine and a glint on the Tower's gold trim.
    for (int side = -1; side <= 1; side += 2)
    {
        int x = px(45) + 59 * side;
        int y = facades[MINE].y + 112;
        int pulse = (frame + (side > 0 ? 3 : 0)) % 8;
        glow(x, y, 8, 8, 0xff983c, (moon ? 146 : 55) + 20 * abs(pulse - 4));
        bar(x - 1, y - 1, 3, 2, pulse < 3 ? white : lit);
    }
    static const Pt gold[] = {{79, 186}, {104, 130}, {108, 79}, {65, 27}};
    Pt gem = gold[frame / 2];
    shine(facades[SKY].x + gem.x, facades[SKY].y + gem.y, cream, 1 + frame % 2);
}
