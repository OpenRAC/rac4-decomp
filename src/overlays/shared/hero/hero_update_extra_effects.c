/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct MessageRecord {
    u16 count;
    u16 pad2;
    u32 last_play_frame;
    u32 level_mask;
} MessageRecord;

typedef struct ItemMoby {
    u8 pad0[0x23];
    u8 alpha;
    u8 pad24[0x74 - 0x24];
    u16 x74;
} ItemMoby;

typedef struct MatchRules {
    u8 pad0[0x32];
    u8 x32;
    u8 pad33;
    s8 x34;
} MatchRules;

extern s32 is_multiplayer;
extern MatchRules *match_rules;
extern s32 current_level;
extern u32 play_time_frames;
extern MessageRecord message_records[];

extern s32 weapon_is_owned(s32, s32);
extern void moby_apply_neutral_light(ItemMoby *);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern s32 func_00515740(u8 *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void func_00523B00(u8 *, s32, s32, s32, s32, f32, f32);
extern void hero_spawn_splash(u8 *, s32, s32, s32);
extern void moby_joint_world_position(u8 *, s32, void *);
extern f32 rand_range(f32, f32);
extern void particle_spawn_warm_spark(void *, u8 *, f32);

/* Counts one more showing of message idx: raises its count (capped), keeps the latest time and
   marks the current level in its level mask. */
static inline void record(s32 idx) {
    MessageRecord *e = &message_records[idx];
    u32 v;

    if (e->count <= 0xFFFE) {
        e->count++;
    }
    v = play_time_frames;
    if (e->last_play_frame < v) {
        e->last_play_frame = v;
    }
    e->level_mask = e->level_mask | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Per-frame update of the hero's extra effects: picks a mode for the two mobys in his second
   item slot, springs some joint angles toward his lean, starts pad or sound requests and, while
   a counter lasts, emits effects from joints 15 and 16. */
void hero_update_extra_effects(u8 *hero) {
    u8 joint_pos[16];
    s32 on_kind_6;
    s32 i;
    u8 *src;
    f32 k;
    f32 m;
    f32 a;
    f32 b;
    f32 lim;
    u32 v;
    s32 on_kind_6_sp;

    if (F(hero, ItemMoby *, 0x2340) != 0) {
        if (is_multiplayer == 1) {
            on_kind_6 = 0;
            if (F(hero, u8 *, 0x2EF4) != 0 && F(F(hero, u8 *, 0x2EF4), s16, 0x2DC) == 6) {
                on_kind_6 = 1;
            }
            if (F(hero, s16, 0x2F8) != 0) {
                F(hero, ItemMoby *, 0x2340)->x74 = 1;
                F(hero, ItemMoby *, 0x2344)->x74 = 1;
            } else if (F(hero, s32, 0x2368) == 0x11 && weapon_is_owned(F(hero, s32, 0x26E4), 0x11) != 0 && !on_kind_6) {
                F(hero, ItemMoby *, 0x2340)->x74 = 2;
                F(hero, ItemMoby *, 0x2344)->x74 = 2;
            } else {
                F(hero, ItemMoby *, 0x2340)->x74 = 0;
                F(hero, ItemMoby *, 0x2344)->x74 = 0;
            }
            if (on_kind_6) {
                F(hero, ItemMoby *, 0x2340)->x74 = 0;
                F(hero, ItemMoby *, 0x2344)->x74 = 0;
            }
            if (match_rules->x32 != 0 && match_rules->x34 != 0 && F(hero, s32, 0x2F14) == 1) {
                F(hero, ItemMoby *, 0x2340)->alpha = F(hero, u8 *, 0x2EF0)[0x23];
                F(hero, ItemMoby *, 0x2344)->alpha = F(hero, u8 *, 0x2EF0)[0x23];
            } else if (current_level == 0x36 || current_level == 0x4A) {
                moby_apply_neutral_light(F(hero, ItemMoby *, 0x2340));
                moby_apply_neutral_light(F(hero, ItemMoby *, 0x2344));
            }
        } else {
            if (F(hero, s32, 0x25CC) == 0x7D) {
                record(0x76A);
                F(hero, ItemMoby *, 0x2340)->x74 = 2;
                F(hero, ItemMoby *, 0x2344)->x74 = 2;
            } else if (F(hero, s16, 0x2F8) != 0) {
                F(hero, ItemMoby *, 0x2340)->x74 = 1;
                F(hero, ItemMoby *, 0x2344)->x74 = 1;
            } else if (F(hero, s32, 0x25D4) == 0xF) {
                F(hero, ItemMoby *, 0x2340)->x74 = 4;
                F(hero, ItemMoby *, 0x2344)->x74 = 4;
            } else if (F(hero, ItemMoby *, 0x2340)->x74 == 4) {
                F(hero, ItemMoby *, 0x2340)->x74 = 0;
                F(hero, ItemMoby *, 0x2344)->x74 = 0;
            }
            if ((u32)(current_level - 6) < 14 || (u32)(current_level - 0x1A) < 14) {
                if (message_records[0x76A].count < 2) {
                    help_message_show_with_cooldown(0x331F, 0x76A, 0xD2F0, 2);
                }
            }
            on_kind_6_sp = 0;
            if (F(hero, u8 *, 0x2EF4) != 0) {
                on_kind_6_sp = F(F(hero, u8 *, 0x2EF4), s16, 0x2DC) == 6;
            }
            if (on_kind_6_sp) {
                F(hero, ItemMoby *, 0x2340)->x74 = 0;
                F(hero, ItemMoby *, 0x2344)->x74 = 0;
            }
        }
        if (F(hero, ItemMoby *, 0x2340) != 0 && F(hero, ItemMoby *, 0x2340)->x74 != 0) {
            F(hero, f32, 0xB8C) = 0.01f;
            F(hero, f32, 0xC3C) = 0.01f;
        }
    }
    if (func_00515740(hero) != 0) {
        return;
    }
    lim = 0.015f;
    if (lim < __builtin_fabsf(F(hero, f32, 0x2B0)) || lim < __builtin_fabsf(F(hero, f32, 0x2B4)) ||
        (lim = 0.017453292f, lim < __builtin_fabsf(F(hero, f32, 0x2B8))) ||
        lim < __builtin_fabsf(F(hero, f32, 0x2BC)) || lim < __builtin_fabsf(F(hero, f32, 0x2C0)) ||
        lim < __builtin_fabsf(F(hero, f32, 0x2C4))) {
        if (F(hero, s16, 0x2F8) != 1) {
            k = 0.2f;
            m = 1.2f;
            F(hero, f32, 0xB44) = -F(hero, f32, 0x2B8);
            F(hero, f32, 0xBF4) = -F(hero, f32, 0x2BC);
            a = math_atan2(k, F(hero, f32, 0x2B0)) * m;
            b = -math_atan2(k, F(hero, f32, 0x2B4)) * m;
            a = MAX(MIN(a, 0.7853982f), -0.17453292f);
            b = MAX(MIN(b, 0.17453292f), -0.7853982f);
            F(hero, f32, 0xCA0) = a;
            F(hero, f32, 0xD50) = b;
            F(hero, f32, 0xB40) = -angle_sub(F(hero, f32, 0x2C0), -a);
            F(hero, f32, 0xBF0) = -angle_sub(F(hero, f32, 0x2C4), -b);
        }
    }
    if (!(F(hero, u16, 0x1F8E) & 0x80)) {
        if (F(hero, s32, 0x25CC) == 3) {
            func_00523B00(hero, 1, 2, 1, 0, 0.021f, 0.002f);
        }
        if (F(hero, s32, 0x25D4) == 4) {
            v = F(hero, u8, 0x1D0C);
            if (v != 0) {
                if (v < 12 && F(hero, u8, 0x434) == 0) {
                    func_00523B00(hero, 1, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        }
        if (F(hero, s32, 0x25D4) == 4) {
            v = F(hero, u8, 0x1D0C);
            if (v != 0) {
                if (v < 2 && F(hero, u8, 0x434) != 0) {
                    hero_spawn_splash(hero, 3, 0x10, 1);
                }
            }
        }
        if (F(hero, s32, 0x1F88) <= 0 || F(hero, s16, 0x1F8C) == 0 || F(hero, u8, 0x434) != 0) {
            return;
        }
        src = 0;
        if (F(hero, u16, 0x1F8E) & 1) {
            src = F(hero, u8 *, 0x2EF0) + 0xC0;
        }
        F(hero, s32, 0x1F88) = F(hero, s32, 0x1F88) - 1;
        moby_joint_world_position(F(hero, u8 *, 0x2EF0), 0xF, joint_pos);
        for (i = 0; i < F(hero, s16, 0x1F8C); i++) {
            particle_spawn_warm_spark(joint_pos, src, F(hero, f32, 0x1F80) + rand_range(-F(hero, f32, 0x1F84), F(hero, f32, 0x1F84)));
        }
        moby_joint_world_position(F(hero, u8 *, 0x2EF0), 0x10, joint_pos);
        for (i = 0; i < F(hero, s16, 0x1F8C); i++) {
            particle_spawn_warm_spark(joint_pos, src, F(hero, f32, 0x1F80) + rand_range(-F(hero, f32, 0x1F84), F(hero, f32, 0x1F84)));
        }
    } else {
        F(hero, s32, 0x1F88) = 0;
    }
}
