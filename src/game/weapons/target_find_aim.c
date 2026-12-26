/* cflags: @stackargs @divpad -mvu0-use-vf0-vf9 -ffast-math */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} MobyClass;

typedef struct {
    f32 f0;
    u8 pad4[8];
    f32 bounding_radius;
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0xBC - 0x36];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

/* An object that may be aimed at, in a list ordered by score. */
typedef struct Candidate {
    Moby *moby;
    f32 score;
    struct Candidate *next;
    struct Candidate **link;
    vu0_q position;
} Candidate;

typedef struct {
    u8 pad0[0x14];
    f32 aim_height;
} Health;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Moby *);
    u8 pad10[4];
    s32 (*f14)(Moby *);
} TargetableMethods;

typedef struct {
    u8 pad0[0x2F8];
    s16 f2F8;
    u8 pad2FA[0x2F14 - 0x2FA];
    s32 team;
} Player;

/* What the last line test met. */
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} Hit;

/* The end of a line test. */
typedef struct {
    vu0_q q;
} Point;

extern s32 is_online_game;
extern s32 D_0021EE28;
extern Hit coll_hit;
extern Moby *target_mobys[];
extern Candidate target_aim_candidates[];
extern Player *hero_list[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 fast_asin(f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern TargetableMethods *class_vtable_get(s32, s32, s32);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);
extern Health *moby_get_damage_vars(Moby *);
extern s32 moby_is_crate(Moby *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 vehicle_moby_is_targetable_by_team(void *, s32);

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_r(vu0_reduce_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_r(vu0_sum_xy(vu0_square(v)), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum[1];

    saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), sum);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b) {
    return dot(*a, *b);
}

/* The same with ACC in a register. */
static __inline__ f32 dot_acc(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 distance(vu0_q a, const vu0_q *b) {
    return length(vu0_sub_xyz(a, *b));
}

static __inline__ f32 x_at(const vu0_q *v) {
    return vu0_lane_x(*v);
}

static __inline__ f32 y_at(const vu0_q *v) {
    return vu0_lane_y(*v);
}

/* The kind of an object's class, 0 without one. */
static __inline__ s32 kind_of(Moby *moby) {
    s32 kind = 0;

    if (moby != 0 && moby->class_data != 0) {
        kind = moby->class_data->kind;
    }
    return kind;
}

/* Whether the object's own hook lets it be aimed at. */
static __inline__ s32 is_offered(Moby *moby) {
    s32 offered = 0;
    TargetableMethods *hook = class_vtable_get(moby->class_id, 12, 40);

    if (hook != 0 && hook->f14(moby) == 0) {
        offered = hook->fC(moby) == 0;
    }
    return offered;
}

Moby *target_find_aim(vu0_q from, vu0_q way, f32 farYaw, f32 farPitch, f32 range, f32 nearPitch, f32 nearYaw, s32 *count, Moby **found, s32 max,
                    Moby **skipped, s32 withKind9, s32 *skippedClasses, s16 onlyShown, s16 upward, s16 withParts, s32 player) STACK_ARGS;

/* Aims a gun: collects the objects inside a cone and within range, orders them by angle and distance and returns the
 * best one with a free line to it. Lists up to max of them, the best one first, if the caller gives a place for them. */
Moby *target_find_aim(vu0_q from, vu0_q aim_direction, f32 max_yaw, f32 max_pitch, f32 range, f32 near_pitch, f32 near_yaw, s32 *count, Moby **found, s32 max_found,
                    Moby **ignored_mobys, s32 withKind9, s32 *ignored_classes, s16 onlyShown, s16 use_object_up, s16 withParts, s32 player) {
    Candidate *tail = 0;
    Moby *best = 0;
    f32 best_score = 999999.0f;
    Candidate *head[1];
    Moby *moby;
    f32 aimYaw, aimPitch;
    s32 used;
    s32 i;

    *count = 0;
    used = 0;
    head[0] = 0;
    if (use_object_up == -1) {
        if (is_online_game == 1) {
            use_object_up = 0;
        } else {
            use_object_up = hero_list[player]->f2F8;
        }
    }
    if (max_yaw == 0.0f) {
        return 0;
    }
    if (max_pitch == 0.0f) {
        return 0;
    }
    if (range == 0.0f) {
        return 0;
    }
    aimYaw = math_atan2(x_at(&aim_direction), y_at(&aim_direction));
    aimPitch = math_atan2(length_xy(aim_direction), vu0_lane_z(aim_direction));
    for (i = 0; (moby = target_mobys[i]) != 0; i++) {
        s32 special, parts, kind9;
        s32 first, second;
        Health *health;
        vu0_q place;
        vu0_q gap;
        f32 far, share, yaw, pitch, limit, score, zero;
        Candidate *entry;

        if (onlyShown != 0 && moby->f31 == 0 && moby->class_id != 0x210D) {
            continue;
        }
        special = 0;
        if (moby->class_id == 0x1A90 || moby->class_id == 0x1ADE) {
            special = 1;
        }
        parts = 0;
        kind9 = moby_is_crate(moby);
        if (moby != 0 && moby->class_data != 0 && moby->class_data->kind == 22 && (moby->mode_flags & 0x4000) && moby->f31 != 0) {
            moby_get_bangle_mask(moby, &first, &second);
            if (second > 0) {
                special = 1;
                parts = 1;
            }
        }
        if (kind9 != 0 && withKind9 == 0) {
            continue;
        }
        if (parts != 0 && withParts == 0) {
            continue;
        }
        health = moby_get_damage_vars(moby);
        if (health == 0 && parts == 0) {
            continue;
        }
        {
            s32 kind = kind_of(moby);

            if (kind == 13) {
                if (vehicle_moby_is_targetable_by_team(moby, hero_list[player]->team) == 0) {
                    continue;
                }
            } else if (kind != 5 && kind9 == 0 && parts == 0) {
                if (is_offered(moby) == 0) {
                    continue;
                }
            }
        }
        if (ignored_mobys != 0) {
            s32 j;

            for (j = 0; ignored_mobys[j] != 0; j++) {
                if (moby == ignored_mobys[j]) {
                    break;
                }
            }
            if (ignored_mobys[j] != 0) {
                continue;
            }
        }
        if (ignored_classes != 0) {
            s32 j;

            for (j = 0; ignored_classes[j] != -1; j++) {
                if (moby->class_id == ignored_classes[j]) {
                    break;
                }
            }
            if (ignored_classes[j] != -1) {
                continue;
            }
        }
        place = moby->position;
        if (health != 0) {
            if (D_0021EE28 != 0 || use_object_up != 0) {
                place = vu0_add_xyz(place, vu0_scale_xyz(moby->basis[2], vu0_load_x(health->aim_height)));
            } else {
                place = vu0_add_z(place, vu0_load_x(health->aim_height));
            }
        } else {
            if (D_0021EE28 != 0 || use_object_up != 0) {
                place = vu0_add_xyz(place, vu0_scale_xyz(moby->basis[2], vu0_float_x(moby->bounding_radius * 0.0009765625f)));
            } else {
                place = vu0_add_z(place, vu0_float_x(moby->bounding_radius * 0.0009765625f));
            }
        }
        gap = vu0_sub_xyz(place, from);
        far = length(gap);
        if (range < far) {
            continue;
        }
        if (far < 0.1f) {
            continue;
        }
        zero = 0.0f;
        share = cubic_hermite_scalar(-2.0f, zero, 1.0f, zero, far / range);
        pitch = zero;
        yaw = pitch;
        if (max_yaw < 3.1415927f || max_pitch < 3.1415927f) {
            if (D_0021EE28 == 0) {
                yaw = angle_distance(math_atan2(vec_x(gap), vec_y(gap)), aimYaw);
                limit = max_yaw;
                if (zero < near_yaw) {
                    limit = near_yaw + (limit - near_yaw) * share;
                }
                if (limit <= yaw) {
                    continue;
                }
                pitch = angle_distance(math_atan2(length_xy(gap), vec_z(gap)), aimPitch);
                limit = max_pitch;
                if (0.0f < near_pitch) {
                    limit = near_pitch + (limit - near_pitch) * share;
                }
                if (limit <= pitch) {
                    continue;
                }
            } else {
                vu0_q up = gravity_get_direction(from, 1);
                f32 gapUp = dot_at(&up, &gap);
                f32 wayUp = dot(up, aim_direction);
                vu0_q first = vu0_scale_xyz(up, vu0_float_x(gapUp));
                vu0_q flatGap = vu0_sub_xyz(gap, first);
                vu0_q rise = vu0_scale_xyz(up, vu0_float_x(wayUp));
                vu0_q flatWay = vu0_sub_xyz(aim_direction, rise);
                f32 gapLength, wayLength, both;

                /* FAKEMATCH: an empty barrier, no instruction. global-alloc ranks by uses against life; without them flatWay
                 * (10 uses in 36 insns) comes behind flatGap (20 in 67) and gets $vf6, where the disc has $vf5; one gives 14, still behind. */
                __asm__("" : "=j"(flatWay) : "0"(flatWay));
                /* FAKEMATCH: the second of the two; 18 uses put flatWay first. */
                __asm__("" : "=j"(flatWay) : "0"(flatWay));
                both = dot(flatWay, flatGap);
                if (both < zero) {
                    continue;
                }
                gapLength = length(flatGap);
                if (gapLength == 0.0f) {
                    continue;
                }
                wayLength = length(flatWay);
                if (wayLength == 0.0f) {
                    continue;
                }
                yaw = 1.5707964f - fast_asin(both / (gapLength * wayLength));
                limit = max_yaw;
                if (0.0f < near_yaw) {
                    limit = near_yaw + (limit - near_yaw) * share;
                }
                if (limit <= yaw) {
                    continue;
                }
                flatGap = vu0_scale_xyz(flatGap, vu0_float_x(wayLength / gapLength));
                flatGap = vu0_add_xyz(flatGap, rise);
                {
                    vu0_q lean = flatGap;
                    f32 leanLength = length(lean) * far;

                    pitch = 1.5707964f - fast_asin(dot_acc(lean, gap) / leanLength);
                }
                limit = max_pitch;
                if (0.0f < near_pitch) {
                    limit = near_pitch + (limit - near_pitch) * share;
                }
                if (limit <= pitch) {
                    continue;
                }
            }
        }
        score = yaw * 3.0f + pitch * (0.2f * far) + far * 0.1f;
        if (kind9 != 0 || special != 0) {
            f32 weight = range * 0.8f;

            score *= weight;
        }
        if (used < 32) {
            entry = &target_aim_candidates[used];
            used++;
        } else {
            entry = tail;
            *entry->link = 0;
        }
        entry->position = place;
        entry->moby = moby;
        entry->score = score;
        if (head[0] != 0) {
            Candidate *other = head[0];

            while (other != 0) {
                if (entry->score < other->score) {
                    break;
                }
                other = other->next;
            }
            entry->next = other;
            if (other != 0) {
                entry->link = other->link;
                *other->link = entry;
                other->link = &entry->next;
            } else {
                tail->next = entry;
                entry->link = &tail->next;
                tail = entry;
            }
        } else {
            tail = entry;
            head[0] = entry;
            entry->link = head;
            entry->next = 0;
        }
    }
    while (head[0] != 0) {
        Candidate *item = head[0];
        Moby *target = item->moby;

        if (item->score < best_score) {
            s32 hit;
            Point end;

            end.q = item->position;

            if (item->moby != 0 && item->moby->class_id == 0x2077) {
                f32 size = item->moby->bounding_radius * 0.0009765625f;

                end.q = vu0_sub_xyz(from, item->position);
                end.q = vu0_resize_at(&end.q, size > 1.0f ? size : 1.0f);
                end.q = vu0_add_xyz(end.q, head[0]->position);
            }
            hit = coll_test_line(&from, &end.q, 0x1002, target, 0) != 0;
            if (hit != 0) {
                if (target->class_id == 0x2008) {
                    if (distance(head[0]->position, &coll_hit.point) < 1.15f || (coll_hit.moby != 0 && coll_hit.moby->class_id == 0x2007)) {
                        hit = 0;
                    }
                }
                if (hit != 0) {
                    head[0] = head[0]->next;
                    continue;
                }
            }
            best = target;
            best_score = head[0]->score;
        }
        if (found != 0 && *count < max_found) {
            found[(*count)++] = target;
        }
        head[0] = head[0]->next;
    }
    if (found == 0) {
        return best;
    }
    if (best != 0) {
        s32 j;

        for (j = 0; j < max_found; j++) {
            if (found[j] == best) {
                if (j != 0) {
                    Moby *other = found[0];

                    found[0] = best;
                    found[j] = other;
                }
                break;
            }
        }
        if (j == max_found) {
            found[0] = best;
        }
    }
    if (*count < max_found) {
        found[*count] = 0;
    }
    return best;
}
