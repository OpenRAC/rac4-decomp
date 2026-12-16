/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 26/236 (9 words differ).
 * First differing words at +0x50, +0x54, +0x58, +0x5C.
 * Review field widths and signedness.
 * Reproduce with python3 tools/check_func.py --version pal func_00489D30__pal nonmatching/pal/game/func_00489D30__pal.c --diff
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
extern void func_0048A7E8(s32 event, s64 argument);
extern void func_00159268(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, void (*)(s32, s64), s64);

s32 func_00489D30__pal(s32 first, s32 index, s32 third, s32 fourth) {
    SoundState *state = &D_002069D0;
    if (state->event == 0) {
        s32 offset = D_001C20C0.offsets[index][0];
        if (offset != 0) {
            s64 address = (s64)offset + D_001C20C0.base;
            state->fC4 = third;
            state->fD0 = 10;
            state->fD4 = 48000;
            state->event = 0xFFFFFFFFU;
            state->fC0 = first;
            state->fC6 = 1;
            state->fCC = 1;
            state->fC2 = fourth;
            func_00159268((s32)address, 0, 0, 0, (s16)fourth, 0, 1, 0, 0, 0x20, func_0048A7E8,
                          (s64)(u32)&state->event);
            return 1;
        }
    }
    return 0;
}
