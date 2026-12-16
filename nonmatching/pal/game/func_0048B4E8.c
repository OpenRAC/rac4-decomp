/* PAL SCES_532.85 near miss. BYTES 67/532 (26 words differ).
 * First differing words at +0xDC, +0xE0, +0xE8, +0xEC.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_0048B4E8 nonmatching/pal/game/func_0048B4E8.c --diff
 */
#include "vu0.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[2];
    u16 channel;
    u8 pad0E[4];
    u16 options;
    u8 *owner;
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

typedef struct {
    u32 id;
    void *data;
    u16 value;
    s16 last;
    u16 gain, timer;
    u8 mode, pad[3];
    s32 a, b;
    u8 *owner;
    vu0_q pos, vel;
    s32 c;
    u8 gap[16];
    s32 flags;
    u8 end[40];
} Channel;
typedef struct {
    u8 pad[0x2c0];
    Channel channels[256];
} Bank;
extern Bank D_001D2280;

extern void func_0048B778(s32, s32, s32, s32 *, s32 *, s32);
extern s32 func_004E2AB8(u8 *owner);
extern s32 func_004E0E28(s32 channel);
extern void func_0048B970(s32 handle, s64 userdata);
extern void func_00159268(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s64);

s32 func_0048B4E8(s32 manager, AudioEntry *entry) {
    u8 workspace[0x40];
    s32 primary;
    s32 secondary;
    s32 mode;
    s32 result = 0;

    func_0048B778(manager, entry->id, entry->kind, &primary, &secondary, (s32)workspace);
    switch (entry->kind) {
    case 0:
    case 1:
    case 2:
        if (entry->owner != 0) {
            mode = 8;
        } else {
            mode = (entry->options & 1) != 0 ? 6 : 7;
        }
        break;
    case 6:
        mode = (entry->options >> 2) & 1;
        break;
    case 4:
        mode = 0;
        break;
    case 3:
    case 5:
    default:
        mode = 2;
        break;
    }

    if (primary != 0) {
        s32 index = (u8)func_004E2AB8(entry->owner);
        s64 priority;
        if (index == 0xFF) {
            goto done;
        }
        result = 0;
        entry->channel = func_004E0E28(index);
        D_001D2280.channels[index].data = entry->pad30;
        D_001D2280.channels[index].value = *(u16 *)(entry->pad30 + 26);
        D_001D2280.channels[index].last = -1;
        D_001D2280.channels[index].gain = 1024;
        D_001D2280.channels[index].owner = entry->owner;
        D_001D2280.channels[index].b = 0;
        D_001D2280.channels[index].c = 0;
        D_001D2280.channels[index].vel = 0;
        if (entry->owner) {
            vu0_q *pos = &D_001D2280.channels[index].pos;
            *pos = *(vu0_q *)(entry->owner + 16);
            ((f32 *)pos)[2] += 1.0f;
        } else {
            u8 *base = (u8 *)&D_001D2280 + (u32)index * 128;
            result = 17;
            qzero(base + 0x2e0);
        }
        D_001D2280.channels[index].id = 0xffffffffU;
        D_001D2280.channels[index].flags = result;
        D_001D2280.channels[index].mode = 8;
        D_001D2280.channels[index].timer = 0;
        D_001D2280.channels[index].a = 0;
        priority = 1;
        if (entry->options & 2) {
            priority = 5;
        }
        result = 1;
        func_00159268(primary, secondary, 0, 0, 0x400, 0, mode, 0, 0, (s32)priority, (s32)func_0048B970,
                      (u64)entry->userdata);
        entry->state = 3;
    }
done:
    return result;
}
