#include "common.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[0xE];
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

extern AudioEntry D_00355DC0[];
s32 D_0021EC98__pal = 0;
extern void func_0048A9A8(void *arg0);

/* Hands out the first idle entry of the three, resetting its tail block; returns whether one was found. */
s32 func_0048B368(void *manager, AudioEntry **out) {
    s32 found = 0;
    s32 i;
    AudioEntry *entry;

    for (i = 0; i < 3; i++) {
        entry = D_00355DC0 + i;
        if (entry->state == 0) {
            D_0021EC98__pal--;
            *out = entry;
            func_0048A9A8(entry->pad30);
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 2; i >= 0; i--) {
        }
    }
    return found;
}
