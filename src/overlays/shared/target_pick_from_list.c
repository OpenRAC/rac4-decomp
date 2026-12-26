/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0xBC - 0x32];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[0x48 - 0x1C];
    s32 f48;
    s32 f4C;
    u8 pad50[0x74 - 0x50];
    s32 f74;
} DamageVars;

typedef struct {
    vu0_q aim_position;
    Moby *target;
    s16 f14;
    s16 f16;
    s16 f18;
    u8 pad1A[2];
    u16 flags;
    u16 f1E;
    f32 f20;
    s32 picked_slot;
    u8 pad28[0x3D - 0x28];
    u8 current_slot;
    u8 f3E;
    s8 path_clear;
    u8 pad40[8];
    f32 f48;
    u8 pad4C[4];
    Moby *candidates[8];
    f32 scores[8];
} TargetList;

typedef struct {
    u8 pad0[0xE0];
    vu0_q fE0;
    u8 padF0[0x2EF0 - 0xF0];
    Moby *moby;
} Player;

extern s32 multiplayer_match_mode;
extern Player *hero_pointers[];
extern void *libc_memset(void *, s32, u32);
extern f32 rand_range(f32, f32);
extern DamageVars *moby_get_damage_vars(Moby *);
extern TargetList *moby_pvar_header_word0c(Moby *);
extern s16 moby_get_target_flags(void *);
extern void target_record_clear(Moby *);
extern s32 moby_is_outside_view_cone(Moby *, Moby *);
extern void target_switch_to_slot(Moby *, TargetList *, s32);
extern s32 shot_path_is_clear(Moby *, vu0_q, f32, f32);
extern vu0_q moby_random_volume_point(void *, s32);

/* v with 1 in its w lane. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(b, b), vu0_ones()), saved));
}

/* Square of the distance between two points seen from above. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    b = vu0_sub_xyz(a, b);
    saved[0] = vu0_sum_xy(vu0_square(b));
    return vu0_read_x(saved[0]);
}

/* Picks a target by chance, each weighted by the difference of two counts of its body. */
static __inline__ void pick_by_chance(Moby *moby, TargetList *contact) {
    f32 chance[8];
    f32 total = 0.0f;
    s32 i;

    libc_memset(chance, 0, 32);
    for (i = 0; i < 8; i++) {
        if (contact->candidates[i] != 0 && (!(contact->scores[i] <= contact->f48) || !(contact->flags & 0x100))) {
            DamageVars *body = moby_get_damage_vars(contact->candidates[i]);

            if (body != 0) {
                chance[i] = body->f48 - body->f4C;
                total += chance[i];
            }
        }
    }
    if (total <= 0.0f) {
        target_record_clear(moby);
    } else {
        s32 picked = 0;
        f32 roll = rand_range(0.0f, total);
        s32 i;

        for (i = 0; i < 8 && !picked; i++) {
            if (roll < chance[i]) {
                target_switch_to_slot(moby, contact, i);
                picked = 1;
            } else {
                roll -= chance[i];
            }
        }
        if (!picked) {
            target_record_clear(moby);
        }
    }
}

/* Picks a target out of the eight that a contact has listed, by chance or by the best score, and returns it. */
Moby *target_pick_from_list(Moby *moby) {
    TargetList *contact = moby_pvar_header_word0c(moby);

    if (contact == 0) {
        return 0;
    }
    contact->picked_slot = -1;
    if (contact->f16 != 2) {
        s32 chosen = -1;
        s32 chosen_near = 0;
        f32 best = 0.0f;
        s32 chosen_foe = 0;
        s32 i;

        if (contact->flags & 0x200) {
            pick_by_chance(moby, contact);
        } else {
            for (i = 0; i < 8; i++) {
                if (contact->candidates[i] != 0) {
                    s32 near = contact->f48 < contact->scores[i];
                    DamageVars *body;
                    f32 score;
                    s32 foe;
                    TargetList *other;

                    if (!near && ((contact->flags & 0x100) || chosen_near)) {
                        continue;
                    }
                    body = moby_get_damage_vars(contact->candidates[i]);
                    if (body == 0) {
                        continue;
                    }
                    score = body->f48 - body->f4C;
                    score /= distance(moby->position, contact->candidates[i]->position);
                    body = moby_get_damage_vars(moby);
                    if (body != 0 && body->f18 == contact->candidates[i]) {
                        score *= 2.0f;
                    }
                    if (contact->candidates[i]->f31 == 0) {
                        score *= 0.66f;
                    }
                    if (contact->candidates[i]->class_id == 0x23F7 && moby->f31 == 0) {
                        score *= 0.33f;
                    }
                    other = moby_pvar_header_word0c(contact->candidates[i]);
                    if (other != 0 && (other->flags & 0x1000)) {
                        score *= 0.1f;
                    }
                    if (moby_get_target_flags(contact->candidates[i]) == 0x10) {
                        score *= 2.0f;
                    }
                    foe = 0;
                    if (moby_get_target_flags(contact->candidates[i]) == 1 && moby_get_target_flags(moby) == 8) {
                        if (moby_is_outside_view_cone(moby, contact->candidates[i])) {
                            foe = 1;
                        }
                    }
                    if ((near && !chosen_near) || (foe == chosen_foe && best < score) || (chosen_foe && !foe && (!chosen_near || near))) {
                        chosen_foe = foe;
                        best = score;
                        chosen = i;
                        chosen_near = near;
                    }
                }
            }
            if (chosen >= 0) {
                target_switch_to_slot(moby, contact, chosen);
            } else {
                target_record_clear(moby);
            }
        }
    }
    if (contact->target != 0) {
        s32 i;
        s32 kind;

        contact->picked_slot = contact->current_slot;
        kind = moby_get_target_flags(contact->target);
        if (kind == 1 && multiplayer_match_mode != 1) {
            Player *player;
            for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
                if (player != 0 && contact->target == player->moby) {
                    contact->aim_position = player->fE0;
                }
            }
        } else if (kind == 1 || (contact->flags & 0x80) || (contact->flags & 0x1000)) {
            contact->aim_position = vu0_scale_xyz(contact->target->bounding_sphere, vu0_const_x(0x3A800000));
            contact->aim_position = set_w1(contact->aim_position);
        } else {
            contact->aim_position = moby_random_volume_point(contact->target, moby_get_damage_vars(contact->target)->f74);
        }
        if (contact->flags & 0x800) {
            contact->path_clear = shot_path_is_clear(moby, contact->aim_position, contact->f20, 0.3f);
        }
        return contact->target;
    } else {
        f32 nearest = 1000000.0f;
        s32 i;

        for (i = 0; i < 8; i++) {
            if (contact->candidates[i] != 0) {
                f32 d = distance2_xy(moby->position, contact->candidates[i]->position);

                if (d < nearest) {
                    contact->picked_slot = i;
                    nearest = d;
                }
            }
        }
    }
    return contact->target;
}
