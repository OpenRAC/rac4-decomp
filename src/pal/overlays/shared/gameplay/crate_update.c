/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
    u16 mode_bits;
} Source;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 group_index;
    u8 pad22[2];
    Source *class_data;
    Moby *next_moby;
    u8 hit_slot;
    u8 pad2D[0x31 - 0x2D];
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[2];
    u64 light_word;
    u8 pad40[0x67 - 0x40];
    u8 f67;
    u8 pad68[0x98 - 0x68];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *pvars;
    u8 padB0[4];
    s16 fB4;
    u8 padB6[6];
    s16 class_id;
    u8 fBE;
    u8 fBF;
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q up_direction;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Physics;

struct Vars {
    u8 pad0[0x50];
    Physics physics;
    u8 pad64[0x120 - 0x64];
    vu0_q velocity;
    Moby *crate_above;
    Moby *f134;
    u8 pad138[4];
    s32 f13C;
    u8 pad140[4];
    s32 contact_frame;
    u64 f148;
    u8 pad150[0xC];
    u8 f15C;
    u8 fuse_frames;
    u8 blast_step;
    u8 pad15F[5];
    f32 spin_angle;
    s32 f168;
    s32 f16C;
    u8 pad170[0x19C - 0x170];
    Moby *repair_drone;
    u8 joint_layer[0x208 - 0x1A0];
    f32 f208;
    u8 pad20C[0x220 - 0x20C];
    s32 f220;
    u8 pad224[4];
    s32 f228;
    u8 pad22C;
    u8 f22D;
};

typedef struct {
    u8 pad0[0x20C];
    Moby *hit_moby;
    Moby *f210;
    u8 pad214[0x2EC - 0x214];
    Moby *f2EC;
    u8 pad2F0[0x2FE - 0x2F0];
    s16 airborne_frames;
    u8 pad300[0x1DD8 - 0x300];
    Moby *ledge_moby;
    u8 pad1DDC[0x25D4 - 0x1DDC];
    s32 state_type;
    u8 pad25D8[0x2EF0 - 0x25D8];
    Moby *moby;
} Player;

typedef struct {
    u8 pad0[0x20];
    Moby *source;
    s32 damage_flags;
    u8 pad28[4];
    f32 damage;
} Hit;

typedef struct {
    u8 pad0[0x3C];
    Moby *moby;
} Slot;

typedef struct {
    vu0_q f0;
    Moby *source;
    s32 damage_flags;
    s32 f18;
    f32 f1C;
    s32 f20;
} Blast;

extern Slot hit_records[];
extern u8 sphere_hit_mobys[];
extern Player *current_hero;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern s32 game_frame_count_l01;
extern Moby *D_L01_00222E34;

extern void moby_delete_pal(void *);
extern s32 crate_init(Moby *);
extern void crate_stack_update(Moby *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern f32 angle_add_pal(f32, f32);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void crate_break(Moby *, s32, Hit *);
extern void crate_give_contents(Moby *);
extern f32 rand_range_pal(f32, f32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void moby_damage_queue_list(Moby *, vu0_q, u8 *, s32, Moby *, s32, s32, s32, s32, f32, f32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern s32 rand_int_pal(s32, s32);
extern void crate_set_broken(void *, s32);
extern s32 view_classify_sphere(vu0_q *, f32);
extern s32 timer_tick_byte(void *);
extern void func_00474368(void *, s32, s32);
extern Moby *repair_drone_spawn(Moby *, s32);
extern s32 moby_group_get_first(Moby **, s32, s32, s32);
extern s32 moby_group_get_next(Moby **, Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern void moby_set_rgb_pal(Moby *, s32, s32, s32);

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum;

    sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector with W set to 1. */
static __inline__ vu0_q as_point(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* The level distance between two points. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* What hit the object itself in this frame, 0 for nothing. */
static __inline__ Hit *struck(Moby *moby, s32 mask, s32 keep) {
    if (moby->hit_slot == 0xFF || (&hit_records[0] + moby->hit_slot)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, keep);
}

/* Whether the state was entered just now. */
static __inline__ s32 entered(Moby *moby) {
    s32 now = (moby->fBE ^ 1) & 1;

    if (now) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether nothing stands on the place of a crate of class 0x1FF. */
static __inline__ s32 place_is_free(Moby *moby) {
    s32 clear = 1;
    Moby *other;

    if (moby->class_id == 0x1FF) {
        for (other = D_L01_00222E34; other != 0; other = other->next_moby) {
            if (other->class_id == 0xCDB && distance_xy(moby->position, other->position) < 5.0f) {
                clear = 0;
            }
        }
    }
    return clear;
}

/* Updates a crate: breaks it on damage or contact, runs its fuse, its blast, and its return after a while. */
void crate_update(Moby *moby) {
    Vars *vars = moby->pvars;
    Physics *physics;
    Hit *hit;
    s32 other_hit;
    s32 breaks;

    if (vars == 0) {
        return;
    }
    if (vars->f228 != 0 && multiplayer_match_mode == 0 && D_0021EE58 == 1 && moby->class_id == 0x1F7) {
        moby_delete_pal(moby);
        return;
    }
    if (vars->f22D != 0 && multiplayer_match_mode == 0 && D_0021EE58 == 0) {
        moby_delete_pal(moby);
        return;
    }
    if (moby->state == 0 && !crate_init(moby)) {
        return;
    }
    if (moby->state == 7) {
        return;
    }
    physics = &vars->physics;
    if (((vars->f13C & 12) && vars->contact_frame != game_frame_count_l01) || length2(vars->velocity) > 0.0f) {
        crate_stack_update(moby);
    }
    if (vars->crate_above == 0) {
        physics->f10 |= 1;
    }
    other_hit = 0;
    hit = struck(moby, 0x581801, 0);
    if (hit != 0 && hit->damage_flags == 0x100000) {
        hit = 0;
        other_hit = 1;
    }
    switch (moby->state) {
    case 1:
        if (entered(moby)) {
            vars->f220 = 0;
        }
        if (moby->class_id == 0x1FF) {
            vars->f208 = vars->spin_angle = angle_add_pal(vars->spin_angle, vars->f168 * vars->f16C * 0.017453292f * 0.020000001f);
            joint_layer_update(moby, vars->joint_layer, 0, 0.0432f, 0.43200004f);
        }
        if (moby->class_id == 0x1F9) {
            if (current_hero->f210 == moby || current_hero->hit_moby == moby || (current_hero->f2EC == moby && current_hero->airborne_frames == 0) ||
                current_hero->ledge_moby == moby || other_hit) {
                if (current_hero->state_type == 15) {
                    crate_break(moby, 1, 0);
                    crate_give_contents(moby);
                } else {
                    moby->f67 = 0;
                    moby->state = 5;
                }
                goto done;
            }
        }
        if (hit == 0 || !(hit->damage > 0.0f)) {
            goto done;
        }
        breaks = 1;
        if (moby->class_id == 0x1F6 && !(hit->damage_flags & 0x1000) && hit->source->class_id != 0x1F9) {
            breaks = 0;
        }
        if (moby->class_id == 0x1F9) {
            moby->state = 5;
            if (hit->damage_flags & 0x1000) {
                moby->f67 = 1;
            } else {
                moby->f67 = (s32)((rand_range_pal(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
            }
            vars->f148 = moby->light_word;
            breaks = 0;
        }
        if (breaks) {
            crate_break(moby, moby->class_id == 0x1F9, hit);
            crate_give_contents(moby);
        }
        break;
    case 2:
        if (--moby->f67 == 0xFF) {
            moby->hit_slot = 0xFF;
            moby->state = 1;
        }
        goto done;
    case 3:
        if (moby->class_id == 0x1F9 && vars->blast_step < 18) {
            {
                Blast blast;
                vu0_q center;
                f32 size;
                s32 touched;

                blast.f1C = 2.0f;
                blast.f0 = moby->fC0;
                blast.source = moby;
                blast.f20 = 0;
                center = vu0_resize_copy(moby->up_direction, 0.5f);
                center = vu0_add_xyz(center, moby->position);
                size = vars->blast_step / 17.0f;
                blast.damage_flags = 0x1801;
                coll_test_sphere(&center, 0x1000, moby, &blast, size + size);
                blast.damage_flags = 0x1800;
                touched = coll_test_sphere(&center, 0x1000, current_hero->moby, 0, size * 3.0f);
                if (touched != 0) {
                    moby_damage_queue_list(moby, center, sphere_hit_mobys, touched, current_hero->moby, 0x800, 0, 0x1800, -1, 4.0f, 1.0f, 1.0f);
                }
                vars->blast_step++;
            }
        } else if (vars->f15C != 0) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            sound_stop_moby_voices(moby, 1);
            moby->fB4 = moby->fB4 < 2 ? moby->fB4 : 1;
            moby->state = 6;
            if (vars->fuse_frames != 0xFF) {
                vars->fuse_frames = rand_int_pal(30, 60);
            }
        } else {
            crate_set_broken(moby, 1);
            return;
        }
        break;
    case 6: {
        vu0_q point;
        Moby *member;

        vars->f220++;
        if (vars->fuse_frames == 0xFF) {
            goto done;
        }
        point = moby->position;
        point = vu0_add_z(point, vu0_lit_x(0.5f));
        point = as_point(point);
        if (view_classify_sphere(&point, moby->f32) == -1 && !(moby->class_id == 0x1F5 && vars->repair_drone != 0) && timer_tick_byte(&vars->fuse_frames) &&
            place_is_free(moby)) {
            moby->fBF = 0;
            if (moby->group_index == 0xFF) {
                func_00474368(moby, 1, -1);
                moby->mode_flags &= 0xFFBE;
                moby->mode_flags |= moby->class_data->mode_bits & 0x1000;
                moby->collision = moby->class_data->f10;
                if (moby->class_id == 0x1F5) {
                    vars->repair_drone = repair_drone_spawn(moby, 0);
                }
                goto done;
            }
            moby_group_get_first(&member, moby->group_index, 0, 0);
            while (member != 0) {
                if (moby != member && !(distance_xy(moby->position, member->position) > 0.1f) && member->state == 1) {
                    Vars *below = member->pvars;

                    if (below->crate_above == 0) {
                        moby->position = member->position;
                        moby->position = vu0_add_z(moby->position, vu0_lit_x(1.0f));
                        below->crate_above = moby;
                        vars->f134 = member;
                        vars->crate_above = 0;
                        moby->state = 1;
                        moby->f31 = 1;
                        moby->mode_flags &= 0xFFFE;
                        moby->collision = moby->class_data->f10;
                        moby->mode_flags |= 0x1000;
                        break;
                    }
                }
                moby_group_get_next(&member, member, 0, 0);
            }
            if (moby->state != 1) {
                f32 height = collision_ground_height(moby->position, 0, 0, 0.5f, 32.0f);

                moby->position = vu0_set_z(moby->position, vu0_float_x(height));
                moby->state = 1;
                vars->crate_above = 0;
                vars->f134 = 0;
                moby->f31 = 1;
                moby->mode_flags &= 0xFFFE;
                moby->collision = moby->class_data->f10;
            }
        }
        break;
    }
    case 5:
        if (moby->f67 == 0) {
            moby->f67 = 149;
            vars->f148 = moby->light_word;
        } else if (moby->f67 >= 13 && hit != 0) {
            moby->f67 = (s32)((rand_range_pal(5.0f, 15.0f) * 5.0f + 2.0f) / 6.0f);
        }
        if (moby->f67 % 50 == 47 || moby->f67 == 11) {
            sound_play_moby_pal(1, 32, moby);
        }
        if (moby->f67 % 50 >= 34 || moby->f67 < 12) {
            moby_set_rgb_pal(moby, 200, 64, 64);
        } else {
            moby->light_word = vars->f148;
        }
        if (moby->f67 == 1 || current_hero->state_type == 22) {
            moby->light_word = vars->f148;
            crate_break(moby, 1, 0);
            crate_give_contents(moby);
        }
        moby->hit_slot = 0xFF;
        moby->f67--;
        goto done;
    case 4:
        if (timer_tick_byte(&moby->f67)) {
            moby->state = 1;
            moby->mode_flags &= 0xFFFE;
        }
        break;
    default:
        goto done;
    }
    moby->hit_slot = 0xFF;
done:
    if (vars->repair_drone != 0 && (vars->repair_drone->state == 0xFE || vars->repair_drone->state == 4)) {
        vars->repair_drone = 0;
    }
}
