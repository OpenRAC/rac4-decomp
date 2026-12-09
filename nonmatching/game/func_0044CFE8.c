/* MATCH (356 bytes, masked).
 * The retail scratchpad addresses must be materialized as literals. The main
 * placement's 16 relocations agree; level copies have different globals.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0044CFE8 nonmatching/game/func_0044CFE8.c --diff
 */
#include "common.h"

typedef struct {
    u8 ready;
    u8 pad1[3];
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u64 selected[7];
} Type1;

extern s32 D_001DFCF8[];
extern u64 D_003D76C0[];
extern u64 D_003D7740[];
extern u64 D_003D7AD0[];
extern u32 D_00237240[];
extern u32 *D_00221E20;
extern u8 *D_00221270, *D_00221274, *D_00221278, *D_0022127C;
extern void func_0044AD28(void);

void func_0044CFE8(void *arg)
{
    Type1 *state = arg;
    s64 depth = (D_001DFCF8[0] >> 13) | 0x01000000;

    D_003D76C0[2] = depth;
    D_003D7740[0] = depth;
    D_00221E20[0] = 0x30000007;
    D_00221E20[1] = (u32)D_003D76C0;
    D_00221E20[2] = 0;
    D_00221E20[3] = 0x50000007;
    D_00221E20 += 4;

    state->f4 = 0;
    state->f8 = 1;
    state->fC = 3;
    state->f10 = 0x7C;
    state->selected[0] = D_003D76C0[6];
    state->selected[1] = D_003D76C0[10];
    state->selected[2] = D_003D76C0[12];
    state->selected[3] = D_003D76C0[8];
    state->selected[4] = D_003D76C0[4];
    state->selected[5] = 0;
    state->selected[6] = D_003D76C0[2];

    D_003D7AD0[0] = (s64)(s32)D_00237240[0x94] |
                  ((u64)(s64)(s32)D_00237240[0x95] << 8) |
                  ((u64)(s64)(s32)D_00237240[0x96] << 16);
    func_0044AD28();

    D_00221270 = (u8 *)0x70000000;
    D_00221274 = (u8 *)0x70001000;
    D_00221278 = (u8 *)0x70001400;
    D_0022127C = (u8 *)0x70001C00;
    state->ready = 1;
}
