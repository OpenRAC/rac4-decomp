/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q tail_position;
    vu0_q head_position;
    vu0_q direction;
    u8 p30[4];
    f32 length;
    f32 age_frames;
    f32 damage;
    u8 p40[0xC];
    s32 f4C;
    s32 f50;
    u8 p54[4];
    s32 damage_flags;
} PulseVars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    PulseVars *vars;
    u8 pB0[0xB8 - 0xB0];
    struct Moby *owner;
    s16 class_id;
    u8 fBE;
} Moby;

typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 source_class;
    f32 f1C;
    s32 f20[4];
} DamageRecord;

typedef struct {
    u8 p0[0x18];
    Moby *moby;
    u8 p1C[4];
    vu0_q f20;
} CollisionHit;

extern CollisionHit D_L01_00242440;
extern s32 D_L00_00222390;
extern s32 draw_callbacks;

extern f32 rand_angle_pal(void);
extern u8 *particle_spawn_fading_ember(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void damage_record_init_pal(DamageRecord *, Moby *, s32, f32, vu0_q);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void pulse_spawn_hit_explosion(vu0_q *, s32, s32);
extern void beam_draw_flickering_from_pvars(void *);
extern void func_L01_004850D0(vu0_q *);
extern void moby_delete_pal(void *);

/* The distance from a to b on the ground plane. */
static inline f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(b, a))), saved));
}

/* Updates a pulse: its head speeds up every frame and stops at the first thing it meets; from frame 15 the tail
   catches up, the damage fades from frame 84, and at frame 90 it is removed.
   The second pair of braces round each record lets the later slots of the stack reuse its place. */
void pulse_update(Moby *pulse) {
    PulseVars *vars = pulse->vars;
    f32 damage = vars->damage;
    vu0_q previous, velocity, step;
    vu0_q *head;

    vars->age_frames += 1.0f;
    if (vars->age_frames > 84.0f) {
        damage *= 1.0f - (vars->age_frames - 84.0f) / 6.0f;
    }
    if (vars->age_frames > 2.0f) {
        previous = vars->head_position;
    } else {
        previous = vars->tail_position;
    }
    head = &vars->head_position;
    particle_spawn_fading_ember(head, &D_L00_00222390, 3, 0x60, vars->f50, (s32)rand_angle_pal(), 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->age_frames < 15.0f) {
        vars->length += 0.40000004f;
        vars->head_position = vu0_resize_at(&vars->direction, vars->length);
        velocity = vu0_resize_at(&vars->direction, 0.080000006f);
        /* Two nested blocks, as an inline with a block of its own gives: with one, the disc's stack slots do not come out. */
        {
            {
                DamageRecord record;

                damage_record_init_pal(&record, pulse, vars->damage_flags, damage, velocity);
                record.source_class = pulse->class_id;
                vars->head_position = vu0_add_xyz(vars->tail_position, vars->head_position);
                /* A point behind the head, which nothing reads. */
                vu0_resize_at(&vars->direction, -0.40000004f);
                if (coll_test_line(&vars->head_position, &previous, 0x1000, pulse->owner, &record)) {
                    CollisionHit *hit = &D_L01_00242440;

                    if (hit->moby != pulse->owner && (hit->moby == 0 || hit->moby->class_id != 0x1C7F)) {
                        vu0_q *point = &hit->f20;

                        vars->head_position = *point;
                        if (!(pulse->fBE & 4)) {
                            pulse_spawn_hit_explosion(point, 0x14, vars->f4C);
                            pulse->fBE |= 4;
                        }
                        moby_delete_pal(pulse);
                        return;
                    }
                }
                step = vu0_resize_at(&vars->direction, 0.40000004f);
                vars->tail_position = vu0_add_xyz(vars->tail_position, step);
            }
        }
        callback_list_append_pal(&draw_callbacks, beam_draw_flickering_from_pvars, pulse);
    } else if (vars->age_frames < 90.0f) {
        if (0.40000004f < distance_xy(vars->head_position, vars->tail_position)) {
            vars->length += 0.40000004f;
            vars->head_position = vu0_resize_at(&vars->direction, vars->length);
            velocity = vu0_resize_at(&vars->direction, 0.080000006f);
            {
                {
                    DamageRecord record;

                    damage_record_init_pal(&record, pulse, vars->damage_flags, damage, velocity);
                    record.source_class = pulse->class_id;
                    vars->head_position = vu0_add_xyz(vars->tail_position, vars->head_position);
                    /* A point behind the head, which nothing reads. */
                    vu0_resize_at(&vars->direction, -0.40000004f);
                    if (coll_test_line(&vars->head_position, &previous, 0x1000, pulse, &record)) {
                        CollisionHit *hit = &D_L01_00242440;

                        if (hit->moby != pulse->owner && (hit->moby == 0 || hit->moby->class_id != 0x1625)) {
                            vu0_q *point = &hit->f20;

                            vars->head_position = *point;
                            if (!(pulse->fBE & 4)) {
                                pulse_spawn_hit_explosion(point, 0x14, vars->f4C);
                                pulse->fBE |= 4;
                            }
                            moby_delete_pal(pulse);
                            return;
                        }
                    }
                    step = vu0_resize_at(&vars->direction, 1.0000001f);
                    vars->tail_position = vu0_add_xyz(vars->tail_position, step);
                }
            }
            callback_list_append_pal(&draw_callbacks, beam_draw_flickering_from_pvars, pulse);
        }
    } else {
        func_L01_004850D0(head);
        moby_delete_pal(pulse);
    }
}
