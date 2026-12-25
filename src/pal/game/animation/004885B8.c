/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[4];
    f32 fC;
    f32 f10;
} Type1;

typedef struct {
    u8 pad0[4];
    Type1 *f4;
} Type2;

typedef struct {
    u8 pad0[0x18];
    Type2 *f18;
} Type3;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x17];
    f32 f24;
    u8 pad28[0x20];
    Type3 *f48[1];
} Type4;

typedef struct {
    u8 pad0[0x24];
    Type4 *f24;
    u8 pad28[0x48];
    f32 f70;
} Type5;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 pad34[0x28];
    Type5 *f5C;
    u8 pad60[0x14];
    s32 f74;
} Type6;

/* Picks among the object's entries the one that best suits the context: highest rank first,
   then a list of tie-breaks; returns its index, or 0xFF when none qualifies */
s32 func_004885B8(Type5 *obj, Type6 *ctx, s32 level, s32 kind, f32 pos, f32 dir)
{
    Type1 *best = NULL;
    s32 index = 0xFF;
    s32 i;
    Type1 *cand;
    f32 scale;
    f32 cs;
    f32 bs;

    for (i = 0; i < obj->f24->fC; i++) {
        cand = obj->f24->f48[i]->f18->f4;
        if (cand == NULL) {
            continue;
        }
        if (cand->f6 > ctx->f32) {
            continue;
        }
        if (level < cand->f3) {
            continue;
        }
        if (ctx->f30 < cand->f0) {
            continue;
        }
        if (cand->f5 != 0 && cand->f5 != ctx->f33) {
            continue;
        }
        if (cand->f7 != 0 && !((ctx->f74 >> (cand->f7 - 1)) & 1)) {
            continue;
        }
        if (best == NULL) {
            best = cand;
            index = i;
            continue;
        }
        if (cand->f6 != best->f6) {
            if (cand->f6 <= best->f6) {
                continue;
            }
            best = cand;
            index = i;
            continue;
        }
        if (obj == ctx->f5C || ctx->f5C == NULL) {
            if (cand->f5 != best->f5) {
                if (cand->f5 != ctx->f33) {
                    continue;
                }
                best = cand;
                index = i;
                continue;
            }
            if (cand->f0 != best->f0) {
                s32 a = ctx->f30 - cand->f0;
                s32 b = ctx->f30 - best->f0;
                if (a < b) {
                    best = cand;
                    index = i;
                }
                continue;
            }
        }
        if (cand->f3 != best->f3) {
            s32 a = level - cand->f3;
            s32 b = level - best->f3;
            if (a < b) {
                best = cand;
                index = i;
            }
            continue;
        }
        if (cand->f4 != best->f4) {
            if (kind != cand->f4) {
                continue;
            }
            if (kind == best->f4) {
                continue;
            }
            best = cand;
            index = i;
            continue;
        }
        if (cand->fC != best->fC) {
            scale = obj->f70 / obj->f24->f24;
            cs = cand->fC * scale;
            bs = best->fC * scale;
            if (cs <= 0.0f && pos <= 0.0f && 0.0f < bs) {
                best = cand;
                index = i;
                continue;
            }
            if (0.0f < cs && 0.0f < pos && bs <= 0.0f) {
                best = cand;
                index = i;
                continue;
            }
            if (0.0f < cs && 0.0f < pos && (pos - cs) / (bs - cs) < 0.5f) {
                best = cand;
                index = i;
                continue;
            }
            continue;
        }
        if (cand->f10 != best->f10) {
            if ((0.0f < cand->f10 * dir && best->f10 * dir <= 0.0f)
                || (cand->f10 == 0.0f && dir == 0.0f && best->f10 != 0.0f)) {
                best = cand;
                index = i;
                continue;
            }
            if (0.0f < cand->f10 * dir && (dir - cand->f10) / (best->f10 - cand->f10) < 0.5f) {
                best = cand;
                index = i;
                continue;
            }
            continue;
        }
        if (obj != ctx->f5C && ctx->f5C != NULL) {
            if (cand->f5 != best->f5) {
                if (cand->f5 != ctx->f33) {
                    continue;
                }
                best = cand;
                index = i;
                continue;
            }
            if (cand->f0 != best->f0) {
                s32 a = ctx->f30 - cand->f0;
                s32 b = ctx->f30 - best->f0;
                if (a < b) {
                    best = cand;
                    index = i;
                }
                continue;
            }
        }
        if (cand->f1 != best->f1) {
            s32 a = abs_asm(ctx->f31 - cand->f1);
            s32 b = abs_asm(ctx->f31 - best->f1);
            if (a < b) {
                best = cand;
                index = i;
            }
        }
    }
    return index;
}
