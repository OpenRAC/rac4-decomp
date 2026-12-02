/* Not matching yet. SIZE ours 516 / disc 532.
 * Reproduce with
 * python tools/check_func.py --version pal func_0048B4E8 nonmatching/pal/game/func_0048B4E8.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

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

extern u8 D_001D2280[];

extern void func_0048B778(void *, s32, u32, u32 *, u32 *, void *);
extern s32 func_004E2AB8(s32 owner);
extern s32 func_004E0E28(s32 channel);
extern void func_0048B970(s32 handle, s64 userdata);
extern void func_00159268(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s64);

/* Select a channel, initialize its state and submit the sound command. */
s32 func_0048B4E8(void *manager, AudioEntry *entry)
{
    u8 workspace[0x40];
    u32 primary;
    u32 secondary;
    s32 mode;
    s32 result = 0;

    func_0048B778(manager, entry->id, entry->kind, &primary, &secondary, workspace);
    switch (entry->kind) {
    case 0:
    case 1:
    case 2:
        if (*(s32 *)((u8 *)entry + 0x14) != 0) {
        mode = 8;
        } else {
        mode = (*(u16 *)((u8 *)entry + 0x12) & 1) != 0 ? 6 : 7;
        }
        break;
    case 6:
        mode = (*(u16 *)((u8 *)entry + 0x12) >> 2) & 1;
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
        s32 index = (u8)func_004E2AB8(*(s32 *)((u8 *)entry + 0x14));
        s32 byte_index;
        u8 *channel;
        s32 priority;
        if (index == 0xFF) {
        goto done;
        }
        result = 0;
        *(u16 *)((u8 *)entry + 0xC) = func_004E0E28(index);
        byte_index = index * 0x80;
        channel = D_001D2280 + byte_index;
        *(void **)(channel + 0x2C4) = entry->pad30;
        *(s16 *)(channel + 0x2CA) = -1;
        *(u16 *)(channel + 0x2C8) = *(u16 *)((u8 *)entry + 0x4A);
        *(u16 *)(channel + 0x2CC) = 0x400;
        *(s32 *)(channel + 0x2D8) = 0;
        *(s32 *)(channel + 0x2DC) = *(s32 *)((u8 *)entry + 0x14);
        *(s32 *)(channel + 0x300) = 0;
        *(u128 *)(D_001D2280 + byte_index + 0x2F0) = 0;
        if (*(s32 *)((u8 *)entry + 0x14) != 0) {
                *(u128 *)(D_001D2280 + byte_index + 0x2E0) = *(u128 *)(*(u8 **)((u8 *)entry + 0x14) + 0x10);
                *(f32 *)(channel + 0x2E8) += 1.0f;
        } else {
                result = 17;
                *(u128 *)(channel + 0x2E0) = 0;
        }
        channel = D_001D2280 + byte_index;
        *(u32 *)(channel + 0x2C0) = (u32)-1;
        *(s32 *)(channel + 0x314) = result;
        *(u8 *)(channel + 0x2D0) = 8;
        *(u16 *)(channel + 0x2CE) = 0;
        *(s32 *)(channel + 0x2D4) = 0;
        priority = 1;
        if (*(u16 *)((u8 *)entry + 0x12) & 2) {
                priority = 5;
        }
        result = 1;
        func_00159268(primary, secondary, 0, 0, 0x400, 0, mode, 0, 0,
                         priority, (s32)func_0048B970, (u64)entry->userdata);
        entry->state = 3;
    }
done:
    return result;
}
