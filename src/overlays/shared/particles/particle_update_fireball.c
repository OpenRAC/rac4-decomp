/* cflags: -mvu0-use-vf0-vf5 @divpad -Wa,-mips4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    vu0_q velocity;
    s32 color;
    s32 end_color;
    u8 spin;
    u8 flags;
    u8 generation;
    u8 duration;
    f32 end_size;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern f32 frame_load_ratio;
extern vu0_q camera_position_l00_menu[];
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_byte(void *);
extern s32 color_mix(s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void particle_free(Particle *);
extern Particle *particle_spawn_random_velocity(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, s32, f32);

/* The length of v. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q weight = vu0_ones();
    vu0_q sum = vu0_sum_slot_xyz(vu0_square(v), weight, &saved[1]);

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* A ball of fire: it slows down as it moves, grows to its size and goes from one colour to another; most of the way
 * through its life it throws five smaller ones off. At its end it turns once into smoke, or into a last puff that
 * rises and fades. */
void particle_update_fireball(Particle *p) {
    Vars *vars = &p->vars;
    s32 i;
    s32 duration;

    p->angle++;
    if ((vars->flags ^ 1) & 1) {
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        if (vars->flags & 4) {
            p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_const_x(0x3B326750));
        }
        {
            f32 drag = (vars->flags & 2) ? 0.6f : 0.8f;
            p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_float_x(drag));
        }
        if (p->life == (s32)(vars->duration * 0.85f) && vars->generation < 2 && !(vars->flags & 4)) {
            vu0_q *position = &p->position;

            for (i = 4; i >= 0; i--) {
                f32 jitter = rand_range(0.9f, 1.1f);
                s32 life, spin;
                f32 speed;

                duration = vars->duration;
                life = duration * jitter;
                spin = vars->spin;
                speed = vu0_load_f(&((Vec4 *)&vars->velocity)->w) * rand_range(0.85f, 1.0f);
                particle_spawn_random_velocity(position, &vars->velocity, vars->color, vars->end_color, life, spin,
                              vars->generation + 1, vars->end_size, vars->flags, speed);
            }
        }
        if (!(vars->flags & 4)) {
            f32 size = vars->end_size;
            f32 total = vars->duration;
            f32 a, b, age, root, low, high, distance;

            b = (total * 8.0f - total * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (total * 3.0f + b * 8.0f * size) / (size * -8.0f);
            age = total - p->life;
            root = sqrt_asm(b * b - a * 4.0f * age);
            high = -b + root;
            low = -b - root;
            low /= a + a;
            high /= a + a;
            if (low < high) {
                p->size = high;
            } else {
                p->size = low;
            }
            distance = length_of(vu0_sub_xyz(p->position, camera_position_l00_menu[0]));
            if (distance < 10.0f) {
                p->size *= distance * 0.075f + 0.25f;
            }
        }
        if (vars->flags & 2) {
            p->color = color_mix(vars->color, 0xFFFFFFF, (f32)p->life / (f32)vars->duration);
        } else {
            p->color = color_mix(vars->end_color, vars->color, (f32)p->life / (f32)vars->duration);
        }
        timer_tick_byte(&vars->spin);
        if (timer_tick_short(&p->life)) {
            if (vars->flags & 2) {
                s32 frames = vars->duration * 3;

                p->life = frames;
                vars->duration = frames;
                vars->flags = (vars->flags & ~2) | 4;
                vars->velocity = vu0_resize_copy(vars->velocity,
                                                 vu0_load_f(&((Vec4 *)&vars->velocity)->w) * rand_range(1.6f, 2.0f));
            } else {
                vars->color = vars->end_color;
                vars->end_color = p->render == 0x48 ? 0 : 0x0F2F3F3F;
                vars->flags |= 1;
                duration = rand_int(vars->duration * 2, vars->duration * 3);
                if (vars->flags & 8) {
                    duration *= 5;
                }
                vars->duration = duration;
                p->life = (u8)duration;
            }
        }
    } else {
        s32 second = (s32)(vars->duration * 0.75f) + 1;
        s32 first = (s32)(vars->duration * 0.25f) + 1;

        p->vars.velocity = vu0_add_z(p->vars.velocity, vu0_const_x(0x3A5A740E));
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_const_x(0x3F7AE148));
        if (second < p->life) {
            p->color = color_mix(vars->end_color, vars->color, (f32)(p->life - second) / (f32)first);
        } else if (p->render == 0x48) {
            p->life = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->life * 15 / second) << 24);
        }
        if (frame_load_ratio > 1.0f) {
            timer_tick_short(&p->life);
        }
        if (timer_tick_short(&p->life)) {
            particle_free(p);
        }
    }
}
