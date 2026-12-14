/* Drive a ROM via mGBA's public core API. Input only, no bus writes. */
#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/core/interface.h>
#include <mgba/core/log.h>
#include <mgba/gba/core.h>
#include <stdio.h>
#include <stdlib.h>

static color_t pixels[160 * 240];

/* Optional read-only telemetry. Attach on the first 'a' command so a normal
 * campaign does not spend time measuring every mixer sample. */
static unsigned sampleRate, sampleCount, changes, peak, clipped;
static int prevLeft, prevRight;

static void audioRate(struct mAVStream *stream, unsigned rate)
{
    (void)stream;
    sampleRate = rate;
}

static void audioSample(struct mAVStream *stream, int16_t left, int16_t right)
{
    (void)stream;
    unsigned level = abs(left) > abs(right) ? abs(left) : abs(right);
    if (level > peak)
        peak = level;
    if (level >= 32767)
        clipped++;
    if (sampleCount && (prevLeft != left || prevRight != right))
        changes++;
    prevLeft = left;
    prevRight = right;
    sampleCount++;
}

static struct mAVStream meter = {.audioRateChanged = audioRate, .postAudioFrame = audioSample};

static int capture(unsigned index)
{
    char name[32];
    snprintf(name, sizeof(name), "%u.ppm", index);
    FILE *f = fopen(name, "wb");
    if (!f)
        return 0;
    fprintf(f, "P6\n240 160\n255\n");
    for (unsigned i = 0; i < 160 * 240; ++i) {
        fputc(pixels[i] & 255, f);
        fputc((pixels[i] >> 8) & 255, f);
        fputc((pixels[i] >> 16) & 255, f);
    }
    return fclose(f) == 0;
}

static void logMessage(struct mLogger *log, int category, enum mLogLevel level,
                       const char *format, va_list args)
{
    (void)log;
    (void)category;
    if (level & (mLOG_ERROR | mLOG_FATAL)) {
        vfprintf(stderr, format, args);
        fputc('\n', stderr);
    }
}

/* MemBlock layout of this reference build, read at stable scene boundaries. */
static int reportHeap(struct mCore *core, unsigned base, unsigned size)
{
    unsigned next = base, available = 0, largest = 0;
    do {
        unsigned block = next;
        if (block < base || block > base + size - 16 ||
            core->busRead16(core, block + 2) != 0xa3a3)
            return 0;
        unsigned bytes = core->busRead32(core, block + 4);
        if (bytes > base + size - block - 16)
            return 0;
        if (!core->busRead16(core, block)) {
            available += bytes;
            if (bytes > largest)
                largest = bytes;
        }
        next = core->busRead32(core, block + 12);
        if (next != base && next != block + bytes + 16)
            return 0;
    } while (next != base);
    printf("heap %u %u\n", available, largest);
    return 1;
}

int main(int argc, char **argv)
{
    if (argc != 2 || sizeof(color_t) != 4)
        return 2;
    struct mLogger logger = {.log = logMessage};
    mLogSetDefaultLogger(&logger);
    struct mCore *core = GBACoreCreate();
    if (!core || !core->init(core))
        return 3;
    mCoreInitConfig(core, "ebt");
#ifndef EBT_HEADLESS
    core->setVideoBuffer(core, pixels, 240);
#endif
    if (!mCoreLoadFile(core, argv[1]) || !mCoreLoadSaveFile(core, "fixture.sav", false))
        return 4;
    core->reset(core);
    unsigned keys, frames, addr, index = 0, minSp = 0x03008000;
    char cmd;
    while (scanf(" %c", &cmd) == 1) {
        switch (cmd) {
        case 'f':
            if (scanf("%u%u", &keys, &frames) != 2 || frames > 60000 || keys > 1023)
                return 5;
            core->setKeys(core, keys);
            while (frames--) {
                core->runFrame(core);
                uint32_t sp;
                if (!core->readRegister(core, "sp", &sp))
                    return 9;
                if (sp >= 0x03000000 && sp < minSp)
                    minSp = sp;
            }
            break;
        case 'a':
            if (!sampleRate)
                core->setAVStream(core, &meter);
            printf("audio %u %u %u %u %u\n", sampleRate, sampleCount, changes, peak, clipped);
            sampleCount = changes = peak = clipped = 0;
            break;
        case 'p': {
            uint32_t pc;
            if (!core->readRegister(core, "pc", &pc))
                return 11;
            printf("pc %08x %u\n", pc, core->frameCounter(core));
            break;
        }
        case 'm':
            if (scanf("%x%u", &addr, &frames) != 2 || !frames || frames > 65536)
                return 12;
            printf("block ");
            for (unsigned i = 0; i < frames; ++i)
                printf("%02x", core->busRead8(core, addr + i));
            putchar('\n');
            break;
        case 'h':
            if (scanf("%x%x", &addr, &frames) != 2 || !reportHeap(core, addr, frames))
                return 10;
            break;
        case 'b':
            if (scanf("%x", &addr) != 1)
                return 6;
            printf("memory %08x %08x\n", addr, core->busRead8(core, addr));
            break;
        case 'r':
            if (scanf("%x", &addr) != 1)
                return 6;
            printf("memory %08x %08x\n", addr, core->busRead32(core, addr));
            break;
        case 's':
            if (!capture(index++))
                return 7;
            printf("frame %u %08x\n", core->frameCounter(core), minSp);
            fflush(stdout);
            break;
        case 'q':
            goto done;
        default:
            return 8;
        }
        fflush(stdout);
    }
done:
    mCoreConfigDeinit(&core->config);
    core->deinit(core);
    return 0;
}
