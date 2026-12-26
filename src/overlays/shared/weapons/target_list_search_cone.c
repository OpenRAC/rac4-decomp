/* cflags: @stackargs @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Class *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 mode_flags;
    u8 pad36[0xBC - 0x36];
    s16 class_id;
    u8 fBE;
    u8 padBF[0xE0 - 0xBF];
    vu0_q up_direction;
} Moby;

/* The upward lane of a moby's third axis. */
#define UP_Z(moby) (((f32 *)&(moby)->up_direction)[2])

typedef struct {
    f32 health;
    u8 pad4[0x14 - 4];
    f32 aim_height;
    u8 pad18[0x90 - 0x18];
} DamageVars;

typedef struct Candidate {
    Moby *moby;
    f32 score;
    struct Candidate *next;
    struct Candidate **link;
    vu0_q position;
} Candidate;

typedef struct {
    Candidate *first;
} List;

typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
} HeroMethods;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
} Seat;

typedef struct {
    u32 uid;
    u8 pad4[0x14 - 4];
    HeroMethods *methods;
    u8 pad18[0x25D4 - 0x18];
    s32 f25D4;
    u8 pad25D8[0x2EF4 - 0x25D8];
    Seat *f2EF4;
} Hero;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
    u8 pad33;
    s8 f34;
} MatchRules;

extern Moby *D_002480C0[];
extern Candidate target_search_candidates[];
extern s32 multiplayer_match_mode;
extern MatchRules *match_rules;
extern u32 guber_uid_type_mask;
extern u32 guber_uid_type_shift;

extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);
extern s32 moby_is_crate(void *);
extern Hero *moby_get_guber(Moby *);
extern DamageVars *moby_get_damage_vars(void *);
extern s32 vehicle_moby_is_targetable_by_team(void *, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* The kind of a moby's class, 0 without one. */
static inline s32 class_kind(Moby *moby) {
    if (moby != 0 && moby->class_data != 0) {
        return moby->class_data->kind;
    }
    return 0;
}

/* The length of a vector in the plane. */
static inline f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_r(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The length of a vector. */
static inline f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt_r(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

void *target_list_search_cone(vu0_q from, vu0_q dir, s32 mode, s32 *count, void **out, s32 max, void **skip, s32 any, s32 *skip_class, s16 visible, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch, f32 near_yaw) STACK_ARGS;

/* Searches the 256-entry target list for mobys inside a yaw and pitch cone, scores them by distance and angle,
   and returns the best one with a clear line of sight; out gets the candidates, the best one first. */
void *target_list_search_cone(vu0_q from, vu0_q dir, s32 mode, s32 *count, void **out, s32 max, void **skip, s32 any,
                        s32 *skip_class, s16 visible, f32 far_yaw, f32 far_pitch, f32 range, f32 near_pitch,
                        f32 near_yaw) {
    DamageVars fallback;
    List list;
    Candidate *tail;
    Candidate *entry;
    Candidate *p;
    Moby *best;
    Moby *moby;
    Hero *guber;
    DamageVars *damage;
    f32 aim_yaw, aim_pitch, dist, weight, yaw, pitch, value, best_score, limit;
    s32 used;
    s32 i, vehicle, special, extra, kind;
    vu0_q position, offset;

    fallback.health = 1.0f;
    fallback.aim_height = 0.0f;
    best = 0;
    *count = 0;
    tail = 0;
    list.first = 0;
    used = 0;
    best_score = 999999.0f;

    if (far_yaw == 0.0f) {
        return 0;
    }
    if (far_pitch == 0.0f) {
        return 0;
    }
    if (range == 0.0f) {
        return 0;
    }

    aim_yaw = math_atan2(vec_x(dir), vec_y(dir));
    aim_pitch = math_atan2(length_xy(dir), vec_z(dir));

    for (i = 0; i < 0x100; i++) {
        moby = D_002480C0[i];
        if (moby == 0) {
            continue;
        }
        if (visible != 0) {
            if (moby->f31 == 0) {
                if (moby->class_id != 0x210D) {
                    s32 n;

                    if (multiplayer_match_mode != 1) {
                        continue;
                    }
                    if (match_rules->f32 == 0) {
                        continue;
                    }
                    if (match_rules->f34 == 0) {
                        continue;
                    }
                    if (moby->class_id == 0x10C2) {
                        continue;
                    }
                    /* Empty on the disc too. */
                    for (n = 0; n < 10; n++) {
                    }
                }
            }
        }
        if (!(moby->mode_flags & 0x1000)) {
            continue;
        }
        if (mode == 0) {
            if (moby->fBE & 0x10) {
                continue;
            }
        } else if (mode == 1) {
            if (moby->fBE & 8) {
                continue;
            }
        }
        special = 0;
        vehicle = moby_is_crate(moby);
        if (moby->class_id == 0x1099 || moby->class_id == 0x253A) {
            special = 1;
        }
        if (vehicle != 0) {
            if (any == 0) {
                continue;
            }
        }
        extra = 0;
        guber = moby_get_guber(moby);
        if (guber != 0) {
            if (((guber->uid & guber_uid_type_mask) >> guber_uid_type_shift) == 0) {
                if (guber->f25D4 == 0x14) {
                    continue;
                }
                if (guber->f2EF4 != 0) {
                    if (guber->f2EF4->f2B0 != 0 && guber->f2EF4->f2B0->class_id != 0x10C2) {
                        continue;
                    }
                }
                extra = 1;
            }
            if (guber->methods->f1C(guber, mode) != 0) {
                continue;
            }
            if (moby->class_id == 0x109D) {
                if (guber->methods->f1C(guber, -1) != 0) {
                    continue;
                }
            }
        }
        damage = &fallback;
        if (special == 0) {
            damage = moby_get_damage_vars(moby);
        }
        if (damage == 0) {
            continue;
        }
        if (damage->health <= 0.0f) {
            if (vehicle == 0) {
                continue;
            }
        }
        kind = class_kind(moby);
        if (kind == 0xD) {
            if (vehicle_moby_is_targetable_by_team(moby, mode) == 0) {
                continue;
            }
        } else if (kind != 5 && extra == 0 && vehicle == 0 && special == 0) {
            continue;
        }
        if (skip != 0) {
            s32 n;

            for (n = 0; skip[n] != 0; n++) {
                if (moby == skip[n]) {
                    break;
                }
            }
            if (skip[n] != 0) {
                continue;
            }
        }
        if (skip_class != 0) {
            s32 n;

            for (n = 0; skip_class[n] != -1; n++) {
                if (moby->class_id == skip_class[n]) {
                    break;
                }
            }
            if (skip_class[n] != -1) {
                continue;
            }
        }
        position = moby->position;
        value = vu0_load_f(&UP_Z(moby));
        if (value < 0.95f) {
            position = vu0_add_xyz(position, vu0_scale_xyz(moby->up_direction, vu0_load_x(damage->aim_height)));
        } else {
            position = vu0_add_z(position, vu0_load_x(damage->aim_height));
        }
        offset = vu0_sub_xyz(position, from);
        dist = length_xyz(offset);
        if (range < dist) {
            continue;
        }
        if (dist < 0.1f) {
            continue;
        }
        weight = cubic_hermite_scalar(-2.0f, 0.0f, 1.0f, 0.0f, dist / range);
        yaw = 0.0f;
        pitch = 0.0f;
        if (far_yaw < 3.1415927f || far_pitch < 3.1415927f) {
            yaw = angle_distance(math_atan2(vec_x(offset), vec_y(offset)), aim_yaw);
            limit = far_yaw;
            if (0.0f < near_yaw) {
                limit = near_yaw + (limit - near_yaw) * weight;
            }
            if (limit <= yaw) {
                continue;
            }
            pitch = angle_distance(math_atan2(length_xy(offset), vec_z(offset)), aim_pitch);
            limit = far_pitch;
            if (0.0f < near_pitch) {
                limit = near_pitch + (limit - near_pitch) * weight;
            }
            if (limit <= pitch) {
                continue;
            }
        }
        value = dist + yaw * dist + pitch * dist;
        if (vehicle != 0) {
            value += 8.0f;
        }
        if (extra != 0) {
            value += -8.0f;
        }
        if (used < 32) {
            entry = &target_search_candidates[used];
            used++;
        } else {
            entry = tail;
            *entry->link = 0;
        }
        entry->position = position;
        entry->moby = moby;
        entry->score = value;
        if (list.first != 0) {
            p = list.first;
            while (p != 0) {
                if (entry->score < p->score) {
                    break;
                }
                p = p->next;
            }
            entry->next = p;
            if (p != 0) {
                entry->link = p->link;
                *p->link = entry;
                p->link = &entry->next;
            } else {
                tail->next = entry;
                entry->link = &tail->next;
                tail = entry;
            }
        } else {
            tail = entry;
            list.first = entry;
            entry->link = &list.first;
            entry->next = 0;
        }
    }

    while (list.first != 0) {
        Moby *target = list.first->moby;
        if (list.first->score < best_score) {
            if (coll_test_line(&from, &list.first->position, 0x1002, target, 0) != 0) {
                list.first = list.first->next;
                continue;
            }
            best = target;
            best_score = list.first->score;
            if (out != 0 && *count < max) {
                out[(*count)++] = target;
            }
        }
        list.first = list.first->next;
    }

    if (out != 0) {
        if (best != 0) {
            s32 n;

            for (n = 0; n < max; n++) {
                if (out[n] == best) {
                    if (n != 0) {
                        void *first = out[0];

                        out[0] = best;
                        out[n] = first;
                    }
                    break;
                }
            }
            if (n == max) {
                out[0] = best;
            }
        }
        if (*count < max) {
            out[*count] = 0;
        }
    }
    return best;
}
