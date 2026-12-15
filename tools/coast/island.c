#include "landmarks.h"

typedef byte8 Block[128];
typedef struct
{
    int score;
    int value;
} Entry;
static Palette palettes[13];
static Entry lookup[13][32768];

static void writeFile(const char *route, const char *suffix, const void *data, size_t bytes)
{
    char path[256];
    snprintf(path, sizeof(path), COAST_OUTPUT "/%s%s.bin", route, suffix);
    FILE *fp = fopen(path, "wb");
    if (!fp || fwrite(data, 1, bytes, fp) != bytes || fclose(fp))
        fail("Write failed", path);
}
static void writeWords(const char *route, const char *suffix, const half *words, size_t count)
{
    byte8 bytes[COLS * ROWS * 4];
    if (count > sizeof(bytes) / 2)
        fail("Oversized table", route);
    for (size_t i = 0; i < count; i++)
    {
        bytes[2 * i] = words[i] & 255;
        bytes[2 * i + 1] = words[i] >> 8;
    }
    writeFile(route, suffix, bytes, count * 2);
}
static void colors(void)
{
    Palette *p = palettes;
    memcpy(p, west.colors, sizeof(palettes));
    memcpy(p[2],
           (Palette){0, 0x214238, 0x225a41, 0x307440, 0x3b9643, 0x61b74d, 0x75cd60, 0x86d982, 0xb5eb71,
                     0xe0ff85, 0xfff389, 0xffae41, 0xf54651, 0x994554, 0xffadc7, 0xfff7d4},
           sizeof(Palette));
    memcpy(p[3],
           (Palette){0, 0x142753, 0x20489d, 0x3264ca, 0x4076d4, 0x2586d5, 0x21abdf, 0x4bd4e4, 0x88edf1,
                     0xeefff9, 0x534360, 0x76536c, 0xab6967, 0xd99473, 0xffdc99, 0x91d687},
           sizeof(Palette));
    memcpy(p[4],
           (Palette){0, 0x292542, 0x49324a, 0x623449, 0x78515c, 0x99535a, 0xb56d55, 0xd89367, 0xffb77b,
                     0xfde6ac, 0x2a6b43, 0x46a353, 0x73ca5b, 0x86d982, 0xc4ed77, 0xfffeed},
           sizeof(Palette));
    memcpy(p[6],
           (Palette){0, 0x1b2b65, 0x3c437e, 0x5e639b, 0x9698cb, 0xc6c8ee, 0xf9f7ff, 0x2960ce, 0x487ff1,
                     0x78ceff, 0x9be8f8, 0xfad367, 0xdc5463, 0xff96a0, 0x88465f, 0xffe8bd},
           sizeof(Palette));
    memcpy(p[7],
           (Palette){0, 0x302353, 0x673445, 0x993544, 0xcc4337, 0xff515b, 0xff8b69, 0xffbb41, 0xffda40,
                     0xffecac, 0xfffcf0, 0x623d84, 0xab75a5, 0xff9fc1, 0xf9c088, 0xde8951},
           sizeof(Palette));
    memcpy(p[8],
           (Palette){0, 0x473042, 0x6d4140, 0x9c604e, 0xbd7549, 0xdf9156, 0xf4ae67, 0xf8d194, 0xe0ba98,
                     0xffe5b9, 0xfff7d2, 0xffffff, 0x678d68, 0x86d982, 0xb8e775, 0xdc6b56},
           sizeof(Palette));
    memcpy(p[10],
           (Palette){0, 0x252953, 0x413950, 0x6e4244, 0x955441, 0xc27746, 0xffae66, 0xffe695, 0xfdfae7,
                     0x2d5943, 0x34864b, 0x77b441, 0xb4df4b, 0xffd439, 0xf04456, 0x77d899},
           sizeof(Palette));
    memcpy(p[12],
           (Palette){0, 0x273259, 0x385484, 0x4574ae, 0x6694d2, 0x80b9f1, 0xa8eaf7, 0xffffff, 0xbabfe2,
                     0x665771, 0xb76358, 0xe06956, 0xffb144, 0xffeb95, 0x87c48b, 0xbdf578},
           sizeof(Palette));
    for (int i = 0; i < 13; i++)
        for (int j = 0; j < 16; j++)
            p[i][j] = day(p[i][j]);
    if (moon)
    {
        memcpy(p[3],
               (Palette){0, 0x061345, 0x091c63, 0x142d75, 0x11397c, 0x165398, 0x1587b3, 0x46bcd6,
                         0x8df7ff, 0xe5ffff, 0x30264b, 0x50305a, 0x764864, 0xac7d88, 0xffc77d, 0x41776d},
               sizeof(Palette));
        memcpy(p[6],
               (Palette){0, 0x0c1538, 0x282c86, 0x243ba1, 0x315cdc, 0x1677de, 0x48bcff, 0x52fffd,
                         0x818adc, 0xc6cdfa, 0xfffefa, 0xffdc6d, 0xf69dff, 0xff7073, 0x904889, 0xd89bbd},
               sizeof(Palette));
        memcpy(p[7],
               (Palette){0, 0x24234d, 0x422c42, 0x71274b, 0xaf2945, 0xf64344, 0xff826a, 0xffb12b,
                         0xffdf53, 0xfff59e, 0xfffdea, 0x886991, 0xbb85b6, 0xff9fc1, 0xd59a64, 0xb66d53},
               sizeof(Palette));
        memcpy(p[8],
               (Palette){0, 0x39223f, 0x533454, 0x805167, 0x976978, 0xac7678, 0xbd8073, 0xce946e,
                         0xdea56a, 0xefba6f, 0xffde87, 0xfff5a0, 0x78587b, 0x836286, 0x8f718d, 0x927389},
               sizeof(Palette));
        memcpy(p[12],
               (Palette){0, 0x111c41, 0x282e61, 0x354681, 0x4b6cb0, 0x5a98f5, 0x6dc9fc, 0xa9f3ff,
                         0xdcd2ff, 0xfffca1, 0xffdc6a, 0xfca74e, 0xc77352, 0x7e5253, 0x826b90, 0x506481},
               sizeof(Palette));
    }
    for (int i = 0; i < 13; i++)
    {
        for (int j = 1; j < 16; j++)
            p[i][j] = unpack(native(p[i][j]));
        p[i][0] = 0;
        for (int k = 0; k < 32768; k++)
        {
            Color a = unpack(k);
            Entry best = {10000000, 1};
            for (int j = 1; j < 16; j++)
            {
                Color b = p[i][j];
                int dr = rr(a) - rr(b), dg = gg(a) - gg(b), db = bb(a) - bb(b);
                int d = 3 * dr * dr + 5 * dg * dg + 3 * db * db;
                if (d < best.score)
                    best = (Entry){d, j};
            }
            lookup[i][k] = best;
        }
    }
}
static void paint(void)
{
    backdrop();
    plateau();
    buildings();
    decorate();
    bridge(57, 63, 22);
    bridge(57, 65, 29);
    bridge(51, 59, 11);
    quay();
    barStage();
    lighthouse();
    belvedere();
    garlands();
    rock(px(58), px(19), 15, true);
    rock(px(60), px(20), 11, true);
    rock(px(56), px(10), 10, true);
    for (int a = 37; a <= 57; a += 20)
        flag(px(a), px(38) - 6, 0);
    for (int a = 39; a <= 55; a += 16)
        lamp(px(a), px(37) + 4, 24);
}
static void animate(void)
{
    ripples();
    brook();
    fountain();
    ferry();
    show();
    beam();
    pavilionLights();
}

// Share identical static or animated blocks in order of first appearance.
// Hash collisions never imply equality. The offset and frame count must fit
// the field renderer, which reserves bit 15 of each index for animation.
enum
{
    SLOTS = 16384,
    CAPACITY = 32768
};
typedef struct
{
    half offset;
    byte8 count;
} TileRange;
static TileRange dictionary[SLOTS];
static Block tiles[CAPACITY];
static unsigned total;

static half bankIndex(const Block *sequence, unsigned count)
{
    const byte8 *p = (const byte8 *)sequence;
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < count * sizeof(Block); i++)
        hash = (hash ^ p[i]) * 16777619u;
    unsigned slot = hash % SLOTS;
    while (dictionary[slot].count)
    {
        TileRange ref = dictionary[slot];
        if (ref.count == count && !memcmp(tiles + ref.offset, sequence, count * sizeof(Block)))
            return ref.offset;
        slot = (slot + 1) % SLOTS;
    }
    if (total + count >= CAPACITY)
        fail("Too many animated tiles", "bank");
    dictionary[slot] = (TileRange){total, count};
    memcpy(tiles + total, sequence, count * sizeof(Block));
    total += count;
    return dictionary[slot].offset;
}

static void encode(const char *route)
{
    static Color still[W * H];
    static half scenes[FRAMES][W * H];
    half inks[13 * 16], grid[COLS * ROWS * 2];
    colors();
    for (int i = 0; i < 13; i++)
        for (int j = 0; j < 16; j++)
            inks[i * 16 + j] = native(palettes[i][j]);
    writeWords(route, ".pal", inks, COUNT(inks));
    frame = 0;
    paint();
    memcpy(still, field, sizeof(field));
    for (frame = 0; frame < FRAMES; frame++)
    {
        memcpy(field, still, sizeof(field));
        animate();
        for (int i = 0; i < W * H; i++)
            scenes[frame][i] = native(field[i]);
    }
    memset(dictionary, 0, sizeof(dictionary));
    total = 0;
    int animated = 0;
    // Pick a palette per 8 px tile across all frames.
    for (int j = 0; j < ROWS; j++)
        for (int i = 0; i < COLS; i++)
        {
            Block seq[FRAMES] = {{0}};
            half sets = 0;
            for (int q = 0; q < 4; q++)
            {
                int a = i * 16 + (q & 1) * 8, b = j * 16 + (q / 2) * 8;
                int pick = 0, best = INT32_MAX;
                for (int k = 0; k < 13; k++)
                {
                    int d = 0;
                    for (int f = 0; f < FRAMES && d < best; f++)
                        for (int y = 0; y < 8; y++)
                            for (int x = 0; x < 8; x++)
                                d += lookup[k][scenes[f][at(a + x, b + y)]].score;
                    if (d < best)
                    {
                        best = d;
                        pick = k;
                    }
                }
                sets |= pick << (4 * q);
                for (int f = 0; f < FRAMES; f++)
                    for (int y = 0; y < 8; y++)
                        for (int x = 0; x < 8; x++)
                        {
                            int addr = at(a + x, b + y), color = lookup[pick][scenes[f][addr]].value;
                            seq[f][q * 32 + y * 4 + x / 2] |= color << (x % 2 * 4);
                        }
            }
            bool changes = memcmp(seq, seq + 1, (FRAMES - 1) * sizeof(Block)) != 0;
            animated += changes;
            half offset = bankIndex(seq, changes ? FRAMES : 1);
            grid[2 * (j * COLS + i)] = offset | (changes ? 0x8000 : 0);
            grid[2 * (j * COLS + i) + 1] = sets;
        }
    writeWords(route, ".index", grid, COUNT(grid));
    writeFile(route, ".tiles", tiles, total * sizeof(Block));
    printf("%s %u blocks, %d animated map cells, %zu bytes\n", route, total, animated,
           total * sizeof(Block));
}

int main(void)
{
    loadTileset(&west, false);
    loadTileset(&east, true);
    loadMon(&milotic, "milotic");
    loadMon(&lotad, "lotad");
    loadMon(&wingull, "wingull");
    loadMon(&bellossom, "bellossom");
    loadMon(&azurill, "azurill");
    loadMon(&machop, "machop");
    loadMon(&makuhita, "makuhita");
    relief();
    moon = false;
    encode("sun");
    half dayMap[COLS * ROWS];
    memcpy(dayMap, solid, sizeof(solid));
    relief();
    moon = true;
    encode("moon");
    if (memcmp(dayMap, solid, sizeof(solid)))
        fail("Day and night collisions differ", "terrain");
    writeWords("collision", "", solid, COUNT(solid));
    Block paper[FRAMES * 4] = {{0}};
    for (int tick = 0; tick < FRAMES; tick++)
        for (int i = 0; i < 4; i++)
        {
            byte8 *cell = paper[tick * 4 + i];
            for (int j = 0; j < 3; j++)
            {
                int x = (i * 3 + j * 6 + tick / 2) & 15, y = (j * 5 + i + tick * 2) & 15;
                unsigned k = (y / 8 * 2 + x / 8) * 32 + y % 8 * 4 + x % 8 / 2;
                int color = j == 0 ? 5 : j == 1 ? 8 : 10;
                cell[k] |= color << (4 * (x % 2));
                if (y % 8 != 7)
                    cell[k + 4] |= color << (4 * (x % 2));
            }
        }
    writeFile("confetti", "", paper, sizeof(paper));
    return 0;
}
