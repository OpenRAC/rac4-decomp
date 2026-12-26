/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xC];
    f32 time;
    f32 speed;
} Traits;

typedef struct {
    u8 pad0[4];
    Traits *traits;
} EntryInfo;

typedef struct {
    u8 pad0[0x18];
    EntryInfo *info;
} Entry;

typedef struct {
    u8 pad0[0x24];
    f32 length;
    u8 pad28[0x20];
    Entry *entries[1];
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x48];
    f32 length;
} Object;

/* One bit per entry of the object: which entries suit each value of a trait. */
typedef struct {
    u64 stance[32];
    u64 rank[7];
    u64 mood[5];
    u64 level[3];
    u64 kind[37];
    u64 side[4];
} TraitMasks;

typedef struct {
    u8 pad0[0x30];
    u8 mood;
    u8 side;
    u8 rank;
    u8 stance;
    u8 pad34[4];
    TraitMasks *otherMasks;
    TraitMasks *ownMasks;
    u8 pad40[0x1C];
    Object *own;
    u8 pad60[0x140];
    u64 otherEntries;
    u64 ownEntries;
} Context;

extern s32 moby_motion_pick_anim(Object *obj, Context *ctx, s32 level, s32 kind, f32 pos, f32 dir);
extern s32 moby_anim_speed_is_closer(f32 value, f32 end, f32 start);

/* Leaves the entries that suit the given value of a trait; as long as there are none, the values
 * around it count too, one step further out at a time. */
#define NARROW(table, index, count, steps)                 \
    {                                                      \
        s32 step = 0;                                      \
        s32 above;                                         \
        s32 below;                                         \
                                                           \
        found = (table)[index];                            \
        while ((found & entries) == 0 && step < (steps)) { \
            step++;                                        \
            above = (index) + step;                        \
            below = (index) - step;                        \
            above = above < (count) ? above : (count) - 1; \
            below = below > -1 ? below : 0;                \
            found |= (table)[above] | (table)[below];      \
        }                                                  \
        entries &= found;                                  \
    }

/* Picks among the object's entries the one that best suits the context, as `moby_motion_pick_anim` does, but
 * from the tables of bit masks when there are any: each trait narrows the set, the most important
 * first, then time and speed decide. Returns its index, or -1. */
s32 moby_motion_pick_anim_by_masks(Object *obj, Context *ctx, s32 level, s32 kind, f32 pos, f32 dir)
{
    TraitMasks *masks = obj == ctx->own ? ctx->ownMasks : ctx->otherMasks;
    u64 entries;
    u64 found;
    s32 rank;
    s32 stance;
    s32 mood;
    s32 side;
    f32 best_speed;
    f32 best_time;
    s32 best;
    s32 i;

    if (masks == NULL) {
        return moby_motion_pick_anim(obj, ctx, level, kind, pos, dir);
    }
    rank = ctx->rank;
    stance = ctx->stance;
    mood = ctx->mood;
    side = ctx->side;
    if (obj == ctx->own || ctx->own == NULL || mood == 0) {
        entries = obj == ctx->own ? ctx->ownEntries : ctx->otherEntries;
        found = entries & masks->rank[rank];
        while (found == 0 && rank > 0) {
            rank--;
            found = entries & masks->rank[rank];
        }
        entries = found;
        found = entries & masks->stance[stance];
        if (found == 0) {
            found = entries & masks->stance[0];
        }
        entries = found;
        if (level != 2) {
            NARROW(masks->mood, mood, 5, 4);
        }
        NARROW(masks->level, level, 5, 2);
        found = entries & masks->kind[kind];
        if (found != 0) {
            entries = found;
        }
        NARROW(masks->side, side, 4, 3);
        best_speed = 0.0f;
        best_time = 0.0f;
        i = 0;
        best = -1;
        for (; entries != 0; entries >>= 1, i++) {
            if ((entries & 1) == 1) {
                Traits *traits = obj->cls->entries[i]->info->traits;
                f32 scale = obj->length / obj->cls->length;
                f32 time = traits->time * scale;
                f32 speed = traits->speed;

                if (best < 0) {
                    best_speed = speed;
                    best_time = time;
                    best = i;
                    continue;
                }
                if (time != best_time) {
                    if (pos == 0.0f) {
                        if (dir != 0.0f && best_speed == 0.0f && 0.0f < time) {
                            best_speed = speed;
                            best_time = time;
                            best = i;
                        }
                        continue;
                    }
                    if (moby_anim_speed_is_closer(pos, best_time, time)) {
                        best_speed = speed;
                        best_time = time;
                        best = i;
                    }
                    continue;
                }
                if (speed != best_speed) {
                    if ((0.0f < speed * dir && best_speed * dir <= 0.0f)
                        || (speed == 0.0f && dir == 0.0f && best_speed != 0.0f)) {
                        best_speed = speed;
                        best_time = time;
                        best = i;
                        continue;
                    }
                    if (0.0f < speed * dir && (dir - speed) / (best_speed - speed) < 0.5f) {
                        best_speed = speed;
                        best_time = time;
                        best = i;
                    }
                }
            }
        }
        return best;
    }
    entries = ctx->otherEntries;
    found = entries & masks->rank[rank];
    while (found == 0 && rank > 0) {
        rank--;
        found = entries & masks->rank[rank];
    }
    entries = found;
    NARROW(masks->level, level, 5, 2);
    found = entries & masks->kind[kind];
    if (found != 0) {
        entries = found;
    }
    found = entries & masks->stance[stance];
    if (found == 0) {
        found = entries & masks->stance[0];
    }
    entries = found;
    NARROW(masks->mood, mood, 5, 5);
    NARROW(masks->side, side, 4, 4);
    best_speed = 0.0f;
    best_time = 0.0f;
    i = 0;
    best = -1;
    for (; entries != 0; entries >>= 1, i++) {
        if ((entries & 1) == 1) {
            Traits *traits = obj->cls->entries[i]->info->traits;
            f32 scale = obj->length / obj->cls->length;
            f32 time = traits->time * scale;
            f32 speed = traits->speed;

            if (best < 0) {
                best_speed = speed;
                best_time = time;
                best = i;
                continue;
            }
            if (time != best_time) {
                if (pos == 0.0f) {
                    if (dir != 0.0f && best_speed == 0.0f && 0.0f < time) {
                        best_speed = speed;
                        best_time = time;
                        best = i;
                    }
                    continue;
                }
                if (moby_anim_speed_is_closer(pos, best_time, time)) {
                    best_speed = speed;
                    best_time = time;
                    best = i;
                }
                continue;
            }
            if (speed != best_speed) {
                if ((0.0f < speed * dir && best_speed * dir <= 0.0f)
                    || (speed == 0.0f && dir == 0.0f && best_speed != 0.0f)) {
                    best_speed = speed;
                    best_time = time;
                    best = i;
                    continue;
                }
                if (0.0f < speed * dir && (dir - speed) / (best_speed - speed) < 0.5f) {
                    best_speed = speed;
                    best_time = time;
                    best = i;
                }
            }
        }
    }
    return best;
}
