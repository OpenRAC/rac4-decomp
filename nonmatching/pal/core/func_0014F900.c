/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 28/612 (16 words differ).
 * In each sel arm the bias/matrix addresses use v1/a0 swapped and are scheduled differently,
 * i = 0 and &dec.pos are set in the other order at loop entry, and the final out = vals + bias
 * loop holds bias in v0 instead of a0.
 * Reproduce: python3 tools/check_func.py --version pal func_0014F900 nonmatching/pal/core/func_0014F900.c --diff
 */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Table1 {
    s32 unk0;
    Vec2f *f4;
    Vec2f *f8;
    s32 unkC;
    Vec2f *f10;
    Vec2f *f14;
    s32 f18;
    s32 *f1C;
} Table1;

typedef struct State1 {
    u8 pad0[0x140];
    f32 f140[12];
    f32 f170[2];
} State1;

extern Table1 D_001A2AC0;
extern Table1 D_001A2F10;
extern Table1 D_001A3268;
extern Table1 D_001A3540;
extern Table1 D_001A37D0;
extern f32 D_001A2450[];
extern f32 D_001A2480[];
extern f32 *D_0016F8E8[];
extern f32 *D_0016F900[];
extern Table1 *D_0016F918[];

typedef struct Decoder1 {
    Table1 *tabs[4];
    s32 pos;
    f32 *bias;
} Decoder1;

void func_0014FB70(Decoder1 *dec, s32 n, s32 *idx, Vec2f *out);

/* Decodes six stages of index pairs into 12 values, each stage adding a 2x(n) matrix product of the
 * values decoded so far, then writes the values plus a bias table to out. */
void func_0014F900(f32 sel, s32 *idx, f32 *out, s32 count, State1 *st) {
    Decoder1 dec;
    f32 **mats;
    f32 *vals;
    f32 *acc;
    Vec2f *src;
    s32 *pos;
    f32 *row;
    f32 sum;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    vals = st->f140;
    acc = st->f170;
    if (sel > 0.8f) {
        dec.tabs[0] = &D_001A2AC0;
        dec.bias = D_001A2450;
        mats = D_0016F8E8;
    } else {
        dec.tabs[0] = &D_001A2F10;
        dec.bias = D_001A2480;
        mats = D_0016F900;
    }
    dec.tabs[1] = &D_001A3268;
    dec.tabs[2] = &D_001A3540;
    dec.tabs[3] = &D_001A37D0;
    dec.pos = 0;
    pos = &dec.pos;
    for (i = 0; i < 6; i++) {
        if (i < 4) {
            func_0014FB70(&dec, i, &idx[dec.pos], (Vec2f *)&vals[dec.pos]);
        } else {
            src = &D_0016F918[i - 4]->f4[idx[dec.pos]];
            vals[dec.pos] = src->x;
            vals[dec.pos + 1] = src->y;
        }
        n = *pos;
        for (j = 0; j < 2; j++) {
            sum = 0.0f;
            row = mats[i] + j * n;
            for (k = 0; k < n; k++) {
                sum += row[k] * vals[k];
            }
            acc[j] = sum;
        }
        vals[(*pos)++] += acc[0];
        vals[(*pos)++] += acc[1];
    }
    for (i = 0; i < count; i++) {
        out[i] = vals[i] + dec.bias[i];
    }
}
