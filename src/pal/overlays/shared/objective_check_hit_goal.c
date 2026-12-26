#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 field0, count;
    f32 previous[2];
    s32 field10, required, field18, slot;
    s16 seconds;
    u8 kind;
    u8 pad23[2];
    u8 minTypes, minGroups, maximum;
    u8 pad28[3];
    u8 recent, override, reset;
    s16 threshold;
    u8 pad30[0x54];
    s32 types, groups;
    u8 pad8C[0xC];
    u8 failed;
    u8 pad99[7];
    s32 records[64];
    s32 ids[64];
} State;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x9B];
    s16 type;
    u8 padBE[0x42];
} Moby;

typedef struct { s32 frame; } Clock;
extern Clock game_frame_count;
extern Moby *moby_array;
extern u8 *local_hero_get(s32);
extern u8 *moby_get_damage_vars(Moby *);
extern s32 moby_is_dead_or_excluded(Moby *);

/* Checks whether a level objective is met: 1 when it is. */
s32 objective_check_hit_goal(u8 *moby)
{
    State *s = *(State **)(moby + 0xAC);

    if (s->failed) return 0;
    if (s->reset && (*(f32 *)(local_hero_get(0) + 0x2E20) < s->previous[0] ||
                     *(f32 *)(local_hero_get(1) + 0x2E20) < s->previous[1])) {
        s32 i;
        s->count = 0;
        for (i = 0; i < 64; i++) s->records[i] = -1;
        return 0;
    }
    if (s->minGroups && !s->seconds) {
        s32 i, count = 0;
        for (i = 1; i < 9; i++) count += (s->groups >> i) & 1;
        if (count < s->minGroups) return 0;
    }
    if (s->minTypes && !s->seconds) {
        s32 i, count = 0;
        for (i = 1; i < 20; i++) count += (s->types >> i) & 1;
        if (count < s->minTypes) return 0;
    }
    if (s->seconds) {
        s32 types, groups;
        s32 i, k;

        s->count = 0;
        for (k = 0; k < 64; k++) {
            if (s->records[k] != -1) {
                if (game_frame_count.frame - s->records[k] > (s32)(s->seconds * 50.0f)) {
                    s->records[k] = -1;
                    s->ids[k] = 0;
                } else {
                    s->count++;
                }
            }
        }
        types = 0;
        groups = 0;
        if (s->minTypes) {
            s->types = 0;
            for (i = 0; i < 64; i++) {
                if (s->ids[i]) {
                    types += !((s->types >> s->ids[i]) & 1);
                    s->types |= 1 << s->ids[i];
                }
            }
        } else if (s->minGroups) {
            s->groups = 0;
            for (i = 0; i < 64; i++) {
                if (s->ids[i]) {
                    groups += !((s->groups >> s->ids[i]) & 1);
                    s->groups |= 1 << s->ids[i];
                }
            }
        }
        if (s->count >= s->required && types >= s->minTypes && groups >= s->minGroups) return 1;
    } else if (s->recent) {
        s32 i;
        s->count = 0;
        for (i = 0; i < 64; i++) {
            if (s->records[i] != -1) {
                if (game_frame_count.frame - s->records[i] > 12) s->records[i] = -1;
                else s->count++;
            }
        }
        if (s->count >= s->required) return 1;
    } else if (s->maximum && !s->override) {
        s32 i, count = 0;
        for (i = 0; i < 20; i++) {
            if (s->records[i] > count) count = s->records[i];
        }
        if (count >= s->required) return 1;
    } else if (s->slot != -1) {
        if (s->kind) {
            u8 *info = moby_get_damage_vars(&moby_array[s->slot]);
            if (info && info[0x46] && info[0x46] != 255 && info[0x46] != s->kind) {
                s->failed = 1;
                return 0;
            }
        }
        if (s->count || moby_is_dead_or_excluded(&moby_array[s->slot])) return 1;
        if (moby_array[s->slot].type == 0x20B5 && moby_array[s->slot].state == 3) return 1;
    } else if (s->threshold) {
        if (s->count >= s->threshold) return 1;
    } else {
        if (s->count >= s->required) return 1;
    }
    return 0;
}
