/* cflags: -fno-opt-stack */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct PointTable {
    s32 unk0;
    Vec2f *f4;
    Vec2f *f8;
    s32 unkC;
    Vec2f *f10;
    Vec2f *f14;
    s32 f18;
    s32 *f1C;
} PointTable;

typedef struct State1 {
    u8 pad0[0x140];
    f32 f140[12];
    f32 f170[2];
} State1;

extern PointTable D_001A2AC0;
extern PointTable D_001A2F10;
extern PointTable D_001A3268;
extern PointTable D_001A3540;
extern PointTable D_001A37D0;
extern f32 D_001A2450[];
extern f32 D_001A2480[];
extern f32 *D_0016F8E8[];
extern f32 *D_0016F900[];
extern PointTable *D_0016F918[];

void func_0014FB70(PointTable **tabs, s32 n, s32 *idx, Vec2f *out);

/* Decodes six stages of index pairs into 12 values, each stage adding a 2x(n) matrix product of the
 * values decoded so far, then writes the values plus a bias table to out. */
void func_0014F900__pal(f32 sel, s32 *idx, f32 *out, s32 count, State1 *st)
{
    PointTable *tabs[4];
    s32 offset;
    f32 *bias;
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
        bias = D_001A2450;
        mats = D_0016F8E8;
        tabs[0] = &D_001A2AC0;
    } else {
        bias = D_001A2480;
        mats = D_0016F900;
        tabs[0] = &D_001A2F10;
    }
    tabs[1] = &D_001A3268;
    tabs[2] = &D_001A3540;
    tabs[3] = &D_001A37D0;
    offset = 0;
    i = 0;
    pos = &offset;
    for (; i < 6; i++) {
        if (i < 4) {
            func_0014FB70(tabs, i, &idx[offset], (Vec2f *)&vals[offset]);
        } else {
            src = &D_0016F918[i - 4]->f4[idx[offset]];
            vals[offset] = src->x;
            vals[offset + 1] = src->y;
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
        out[i] = vals[i] + bias[i];
    }
}
