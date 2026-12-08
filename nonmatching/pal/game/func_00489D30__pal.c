/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 228 / disc 236.
 *
 * The pending-event word is unsigned. The dispatcher has its tracked signed
 * 32-bit first parameter. Retail explicitly sign-normalizes the stream address
 * in its argument register. This draft assumes the stream index is within its
 * 83-entry table and that the signed base plus offset fits in 32 bits. The
 * temporary registers and the order of some event-state stores still differ.
 *
 * Both data pairs pass the positional audit in all 16 placements, for 32
 * verified references. The emitter's callback resolves to the tracked
 * func_00489D30, whose PAL main address is 0048A7E8. The call to func_00159268
 * and the callback address have been verified at the native sites across the
 * 16 placements. The candidate moves both, so the positional audit reports
 * 32 mismatches and 0 unresolved references.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_00489D30__pal \
 *   nonmatching/pal/game/func_00489D30__pal.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0000[0xD81C];
    s32 base;
    s32 offsets[83][2];
} SoundTable;

typedef struct {
    u8 pad00[0xBC];
    u32 event;
    s16 fC0;
    s16 fC2;
    s16 fC4;
    s16 fC6;
    u8 padC8[4];
    s16 fCC;
    u8 padCE[2];
    s32 fD0;
    s32 fD4;
} SoundState;

extern SoundTable D_001C20C0;
extern SoundState D_002069D0;
extern void func_00489D30(s32 event, s64 argument);
extern void func_00159268(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s64);

s32 func_00489D30__pal(s32 first, s32 index, s32 third, s32 fourth)
{
    SoundState *state = &D_002069D0;
    if (state->event == 0) {
        s32 offset = D_001C20C0.offsets[index][0];
        if (offset != 0) {
            s32 address = D_001C20C0.base + offset;
            state->fC4 = third;
            state->fD0 = 10;
            state->fD4 = 48000;
            state->event = 0xFFFFFFFFU;
            state->fC0 = first;
            state->fCC = 1;
            state->fC6 = 1;
            state->fC2 = fourth;
            func_00159268(address, 0, 0, 0, (s16)fourth, 0, 1, 0, 0, 0x20,
                          (s32)func_00489D30, (s64)(u32)&state->event);
            return 1;
        }
    }
    return 0;
}
