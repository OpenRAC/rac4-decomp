/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Hero Hero;

typedef struct {
    s32 f0;
    s32 state_frames;
    struct Moby *first_shell;
    struct Moby *second_shell;
    s32 light_index;
    f32 arc_radius;
    s32 f18;
    Hero *hero;
} LightBurstVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x74];
    LightBurstVars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 rotation[3];
} Moby;

struct Hero {
    u8 pad0[0xF0];
    vu0_q fF0;
    u8 pad100[0x150];
    vu0_q f250;
    u8 pad260[0x2C90];
    Moby *moby;
    u8 pad2EF4[0x1C];
    s32 player_index;
};

typedef struct {
    vu0_q direction;
    u8 pad10[8];
    u8 f18;
    u8 f19;
    u16 class_id;
    u8 pad1C[4];
    s32 active;
    u8 pad24[0xC];
} DamageRecord;

typedef struct {
    vu0_q f0;
    vu0_q position;
} PointLight;

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} ParticleTextureLists;

extern s32 D_002211C0[2];
extern s32 D_0022131C;
extern s32 D_002215D0;
extern s32 D_00222110[2];
extern vu0_q camera_position;
extern vu0_q coll_hit_point;
extern Moby *found_mobys[];
extern PointLight point_lights[];
extern ParticleTextureLists particle_texture_lists;

extern void hero_light_burst_seed_points(Moby *);
extern void hero_light_burst_draw_sparkles(Moby *);
extern void hero_light_burst_add_spiral(Moby *);
extern void hero_light_burst_update_spirals(Moby *);
extern void hero_light_burst_update_sparks(Moby *);
extern void hero_light_burst_draw(void *);
extern void hero_light_burst_add_spark(Moby *, vu0_q *, s32);
extern void hero_light_burst_update_arcs(Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, Moby *, s32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern f32 math_cos(f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern void point_light_remove(s32);
extern void moby_delete_pal(void *);
extern s32 moby_collect_volumes(void *, s32);
extern void *class_vtable_get_pal(s32, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 math_square_pal(f32);
extern void damage_record_init_pal(void *, void *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern vu0_q vector_random_in_box(f32);
extern u32 voice_stream_play_pal(void *, s32, s32, s32, u32);
extern u8 *particle_spawn_falling_puff_pal(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Turns the moby by its three angles. */
static __inline__ void euler_basis(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ void add_to(vu0_q *v, vu0_q other) {
    *v = vu0_add_xyz(*v, other);
}

/* The way from a point to the camera. */
static __inline__ vu0_q to_camera(vu0_q from) {
    return vu0_sub_xyz(camera_position, from);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Updates the burst of light around a hero: arcs and rising rings while it charges, a blow to everything near, then
 * falling sparks until all are gone, when it removes itself with its two shells and its light. The first vector of the
 * damage record is read before it is set, as on the disc: it is made unit length and handed on. */
void hero_light_burst_update(Moby *moby) {
    LightBurstVars *vars = moby->pvars;
    f32 pulse;

    moby->position = vars->hero->moby->position;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        vars->state_frames = 50;
        vars->arc_radius = 0.0f;
        voice_stream_play_pal(&D_002215D0, 6, 6, 0, 0);
    case 1:
        moby->state = 2;
    case 2:
        vars->arc_radius = math_square_pal(1.0f - (f32)vars->state_frames / 50.0f) * 15.0f;
        if (vars->f18 == 0) {
            vu0_q point;
            f32 a = rand_angle_pal();
            f32 b = rand_angle_pal();

            copy(&point, vector_from_angles_pal(&D_00222110, vars->arc_radius, a, b));
            add_to(&point, vars->hero->fF0);
            if (coll_test_line(&vars->hero->fF0, &point, 0, vars->hero->moby, 0)) {
                point = coll_hit_point;
            }
            hero_light_burst_add_spark(moby, &point, 2);
        }
        if (vars->state_frames < 8 && (vars->state_frames & 7) == 0) {
            hero_light_burst_add_spiral(moby);
        }
        if (timer_tick_pal(&vars->state_frames)) {
            vars->state_frames = 100;
            moby->state = 3;
            if (vars->f18 == 0) {
                s32 count = coll_sphere_mobys(&vars->hero->fF0, 12.5f, 0, moby, 0);
                s32 i;

                for (i = 0; i < count; i++) {
                    if (!class_vtable_get_pal(found_mobys[i]->class_id, 6, 0xD0)) {
                        Moby *target = found_mobys[i];

                        if ((target->f30 & 0x500000000000UL) && target != vars->hero->moby &&
                            target->class_id != 0xCE7 && target->class_id != 0xBB8 && target->class_id != 0x268B) {
                            DamageRecord damage;
                            vu0_q origin = vars->hero->fF0;
                            vu0_q away, dir, push;

                            away = vu0_sub_xyz(target->position, origin);
                            vu0_normalize(&away);
                            push = away;
                            dir = damage.direction;
                            vu0_normalize(&dir);
                            damage.direction = dir;
                            damage_record_init_pal(&damage, moby, 0x81800, push, 30.0f);
                            damage.direction = push;
                            damage.direction = vu0_set_w(damage.direction, vu0_w_bits(0x45AFDF66));
                            damage.active = 1;
                            damage.f18 = 5;
                            damage.f19 = 3;
                            damage.class_id = found_mobys[i]->class_id;
                            moby_damage_queue(found_mobys[i], &damage);
                        }
                    }
                }
            }
            hero_light_burst_seed_points(moby);
        }
        break;
    case 3:
        if ((vars->state_frames & 7) == 0) {
            hero_light_burst_add_spiral(moby);
        }
        timer_tick_pal(&vars->state_frames);
        hero_light_burst_draw_sparkles(moby);
        if (vars->state_frames == 33) {
            moby->state = 4;
        }
        break;
    case 4:
        if (timer_tick_pal(&vars->state_frames) && vars->f0 == 0) {
            if (vars->first_shell) {
                moby_delete_pal(vars->first_shell);
            }
            if (vars->second_shell) {
                moby_delete_pal(vars->second_shell);
            }
            if (vars->light_index != -1) {
                point_light_remove(vars->light_index);
            }
            { Hero *hero = vars->hero; D_002211C0[hero->player_index] = 0; }
            moby_delete_pal(moby);
            return;
        }
        break;
    }
    pulse = (math_cos((1.0f - (f32)vars->state_frames / 100.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if (vars->first_shell) {
        *(s32 *)vars->first_shell->pvars = pulse * 32.0f;
        vars->first_shell->rotation[2] = angle_add_pal(vars->first_shell->rotation[2], 0.06283186f);
        euler_basis(vars->first_shell, vars->first_shell->rotation);
        ((f32 *)vars->first_shell->basis)[0] *= 0.5f;
        ((f32 *)vars->first_shell->basis)[5] *= 0.5f;
        ((f32 *)vars->first_shell->basis)[10] = pulse * 1.5f;
        vars->first_shell->position = vars->hero->moby->position;
    }
    if (vars->second_shell) {
        *(s32 *)vars->second_shell->pvars = pulse * 32.0f;
        vars->second_shell->rotation[2] = angle_sub_pal(vars->second_shell->rotation[2], 0.06283186f);
        euler_basis(vars->second_shell, vars->second_shell->rotation);
        ((f32 *)vars->second_shell->basis)[10] = pulse;
        vars->second_shell->position = vars->hero->moby->position;
    }
    if (vars->light_index != -1) {
        PointLight *light = &point_lights[vars->light_index];
        vu0_q ahead;

        ahead = vu0_resize_copy(vars->hero->f250, 0.5f);
        light->position = vu0_add_xyz(vars->hero->moby->position, ahead);
        ahead = to_camera(light->position);
        ahead = vu0_resize_copy(ahead, 0.15f);
        light->position = vu0_add_xyz(light->position, ahead);
        light->position = vu0_set_w(light->position, vu0_w_bits(0x40A00000));
        light->f0 = vu0_set_z(light->f0, vu0_float_x(pulse));
        light->f0 = vu0_set_w(light->f0, vu0_w_bits(0));
    }
    hero_light_burst_update_spirals(moby);
    hero_light_burst_update_sparks(moby);
    hero_light_burst_update_arcs(moby);
    if (vars->f18 && (moby->state == 1 || moby->state == 2)) {
        s32 count = moby_collect_volumes(vars->hero->moby, 0);

        if (count) {
            Shape *shape = (Shape *)0x70000000;
            s32 i;
            s32 n;
            u8 *particle;

            for (i = 0; i < count; i++, shape++) {
                vu0_q start = shape->start;
                vu0_q raw = shape->end;
                vu0_q end = raw;
                f32 radius = vec_w(start);

                if (vec_w(raw) == 0.0f) {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;

                    copy(&pos, start);
                    pos = with_w_one(pos);
                    vector_random_speed_pal(&offset, 0.0f, radius);
                    pos = vu0_add_xyz(pos, offset);
                    n = rand_range_signed_pal(2.0f, 5.0f);
                    size = rand_range_pal(0.8f, 1.3f) * radius;
                    vector_random_speed_pal(&offset, 0.0f, radius * 0.4f);
                    particle_spawn_falling_puff_pal(&pos, &offset, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    particle = particle_spawn_falling_puff_pal(&pos, &offset, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, n, 0x30, 0x30,
                                             size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (particle != 0) {
                        particle[2] = particle_texture_lists.fD4[0];
                    }
                } else {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;
                    vu0_q from = with_w_one(start);
                    vu0_q to = with_w_one(end);
                    s32 acc;
                    f32 t = rand_range_pal(0.0f, 1.0f);

                    /* FAKEMATCH: no instruction. The disc has vmsubax in front of the lqc2 of the end point. Both have the same
                     * priority in sched2, which then takes the one that more instructions depend on: without this reader of ACC
                     * (kept in LO, which the division by 6 below sets again) that is the lqc2, 10 against 9.
                     * The three statements share a line: a line label in front of the call would keep the store out of its delay slot. */
                    pos = vu0_lerp_acc(from, to, vu0_float_x(t), acc); __asm__("" : "+m"(pos) : "l"(acc)); add_to(&pos, vector_random_in_box(radius * 0.4f));
                    n = rand_range_signed_pal(2.0f, 5.0f);
                    size = rand_range_pal(0.8f, 1.3f) * radius;
                    vector_random_speed_pal(&offset, 0.0f, radius * 0.4f);
                    particle_spawn_falling_puff_pal(&pos, &offset, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    particle = particle_spawn_falling_puff_pal(&pos, &offset, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x804020, n, 0x30, 0x30,
                                             size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (particle != 0) {
                        particle[2] = particle_texture_lists.fD4[0];
                    }
                }
            }
        }
    }
    callback_list_append_pal(&D_0022131C, hero_light_burst_draw, moby);
}
