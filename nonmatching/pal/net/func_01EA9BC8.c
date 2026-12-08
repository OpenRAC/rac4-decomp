/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. BYTES 52/180 (22 words differ).
 *
 * The refresh branch aligns. The accumulator loads, rotate expressions and temporary register choices still differ.
 * 5/5 checked references match at their offsets; 0 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EA9BC8 nonmatching/pal/net/func_01EA9BC8.c --diff
 */
#include "common.h"

extern s32 D_00168230[];
extern u32 D_00168BF8;
extern u32 D_00168BFC;
extern u32 D_00168C00;
extern void func_01EA9A48(void);

/* Advances the state index and mixes the next word into three accumulators. */
u32 func_01EA9BC8(void)
{
    s32 *state = D_00168230;
    u32 mix;
    u32 first;
    u32 second;

    if (++state[625] >= 624) {
        func_01EA9A48();
    }
    mix = D_00168C00 ^ state[state[625]];
    first = D_00168BF8;
    second = ((mix << 7) | (mix >> 25)) ^ D_00168BFC;
    first = ((first << 25) | (first >> 7)) ^ mix;
    D_00168BF8 = first;
    D_00168BFC = second;
    D_00168C00 = (first & mix) | (second & ~mix);
    return D_00168C00;
}
