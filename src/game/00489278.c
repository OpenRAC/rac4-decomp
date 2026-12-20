/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef struct { int offset, size; } SoundEntry;
typedef struct { char pad[0xD81C]; int base; SoundEntry entries[1]; } SoundTable;
typedef struct {
    unsigned int handle;
    short track, volume, flags, state, fade, unknown, crossfade, unknown2;
    int poll_interval, sample_rate;
    char tail[8];
} StreamChannel;
typedef struct { u8 pad[0x74]; StreamChannel channel[3]; } StreamState;
extern u8 D_206948[];
extern u8 D_1C2040[];
extern int func_00159258(int, int, int, int, int, int, int, int, int, int,
                         void (*)(int, long), unsigned long);
extern void func_00489D30(int, long);

int func_00489278(int track, int index, int mode, int volume)
{
    StreamState *s = (StreamState *)D_206948;
    SoundTable *d;
    long first;
    int offset;
    if (s->channel[2].handle == 0) {
        d = (SoundTable *)D_1C2040;
        offset = d->entries[index].offset;
        if (offset) {
            s->channel[2].flags = mode;
            s->channel[2].handle = 0xffffffffU;
            s->channel[2].track = track;
            s->channel[2].poll_interval = 10;
            s->channel[2].sample_rate = 48000;
            s->channel[2].state = 1;
            s->channel[2].crossfade = 1;
            s->channel[2].volume = volume;
            first = offset + d->base;
            func_00159258(first, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
                          func_00489D30, (unsigned int)&s->channel[2]);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
