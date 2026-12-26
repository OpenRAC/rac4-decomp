/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 min_level;
    u8 kind;
    u8 f5;
    u8 rank;
    u8 required_bit;
    u8 pad8[4];
    f32 travel_speed;
    f32 turn_direction;
} AnimTraits;

typedef struct {
    u8 pad0[4];
    AnimTraits *traits;
} AnimInfo;

typedef struct {
    u8 pad0[0x18];
    AnimInfo *info;
} AnimSequence;

typedef struct {
    u8 pad0[0xC];
    u8 anim_count;
    u8 padD[0x17];
    f32 scale;
    u8 pad28[0x20];
    AnimSequence *sequences[1];
} MobyClass;

typedef struct {
    u8 pad0[0x24];
    MobyClass *moby_class;
    u8 pad28[0x48];
    f32 scale;
} Moby;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 pad34[0x28];
    Moby *f5C;
    u8 pad60[0x14];
    s32 allowed_bits;
} MotionContext;

/* Picks among the object's entries the one that best suits the context: highest rank first,
   then a list of tie-breaks; returns its index, or 0xFF when none qualifies */
s32 moby_motion_pick_anim(Moby *obj, MotionContext *ctx, s32 level, s32 kind, f32 pos, f32 dir)
{
    AnimTraits *best = NULL;
    s32 index = 0xFF;
    s32 i;
    AnimTraits *cand;
    f32 scale;
    f32 cs;
    f32 bs;

    for (i = 0; i < obj->moby_class->anim_count; i++) {
        cand = obj->moby_class->sequences[i]->info->traits;
        if (cand == NULL) {
            continue;
        }
        if (cand->rank > ctx->f32) {
            continue;
        }
        if (level < cand->min_level) {
            continue;
        }
        if (ctx->f30 < cand->f0) {
            continue;
        }
        if (cand->f5 != 0 && cand->f5 != ctx->f33) {
            continue;
        }
        if (cand->required_bit != 0 && !((ctx->allowed_bits >> (cand->required_bit - 1)) & 1)) {
            continue;
        }
        if (best == NULL) {
            best = cand;
            index = i;
            continue;
        }
        if (cand->rank != best->rank) {
            if (cand->rank <= best->rank) {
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
        if (cand->min_level != best->min_level) {
            s32 a = level - cand->min_level;
            s32 b = level - best->min_level;
            if (a < b) {
                best = cand;
                index = i;
            }
            continue;
        }
        if (cand->kind != best->kind) {
            if (kind != cand->kind) {
                continue;
            }
            if (kind == best->kind) {
                continue;
            }
            best = cand;
            index = i;
            continue;
        }
        if (cand->travel_speed != best->travel_speed) {
            scale = obj->scale / obj->moby_class->scale;
            cs = cand->travel_speed * scale;
            bs = best->travel_speed * scale;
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
        if (cand->turn_direction != best->turn_direction) {
            if ((0.0f < cand->turn_direction * dir && best->turn_direction * dir <= 0.0f)
                || (cand->turn_direction == 0.0f && dir == 0.0f && best->turn_direction != 0.0f)) {
                best = cand;
                index = i;
                continue;
            }
            if (0.0f < cand->turn_direction * dir && (dir - cand->turn_direction) / (best->turn_direction - cand->turn_direction) < 0.5f) {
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
