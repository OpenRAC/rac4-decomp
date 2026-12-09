/* cflags: -mno-split-addresses */
/* NTSC-U: SIZE ours 176 / disc 188.
 * The explicit loop improves aligned control flow but is three instructions short.
 * Retail reloads the global base in the loop and schedules the threshold and
 * conditional stores differently.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_006D1E38 nonmatching/shared/func_L00_006D1E38.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x2FB8];
    u8 f2FB8;
    u8 pad2FB9[3];
    s32 f2FBC;
} Type1;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[8];
    f32 f14;
    u8 pad18[0x18];
    s32 f30;
    s32 f34;
    s32 f38;
} Type2;

typedef struct {
    s16 f0;
    s16 f2;
} Type3;

extern Type2 D_00171B40;
extern Type3 D_L00_004C4818[];

/* Find the last threshold that does not exceed the current total. */
void func_L00_006D1E38(Type1 *arg) {
    Type2 *state = &D_00171B40;
    Type3 *entry = D_L00_004C4818;
    s32 total = 0;
    s32 step = 1400;
    s32 tail = -4000;
    s32 i;

    if (state->f30 == 0 || state->f38 == 0) {
        state->f14 = (f32)state->f8;
    }
    arg->f2FBC = 0;
    arg->f2FB8 = 0;
    i = 0;
    do {
        if (i < 40) {
            total += entry->f0;
        } else if (i < 90) {
            total += step;
        } else {
            total += tail;
        }
        i++;
        if (state->f8 < total) {
            break;
        }
        state->f38 = total;
        tail += 100;
        step += 40;
        ++entry;
    } while (i < 999);
    state->f30 = (s32)state->f14;
    state->f38 = total - state->f38;
}
