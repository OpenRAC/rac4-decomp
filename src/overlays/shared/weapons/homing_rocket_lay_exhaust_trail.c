/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x4D];
    u8 mode;
    u8 pad4E[0x58 - 0x4E];
    f32 step;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x270];
    vu0_q down;
} Player;

extern Player *current_hero;
extern u8 *particle_texture_table[];
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 random_next_int(void);
extern s32 color_cycle_get(s32);
extern u8 *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Lays the exhaust trail of a missile: a glowing particle every 0.15 units from its last position to this one.
 * kind is not read; `homing_rocket_update` passes it. */
void homing_rocket_lay_exhaust_trail(Moby *moby, vu0_q from, s32 kind) {
    Vars *vars = moby->vars;
    vu0_q point = from;
    vu0_q velocity;
    vu0_q step;
    vu0_q dir;
    s32 upgraded;
    s32 count;
    s32 i;

    count = (s32)(vars->step / 0.15f);
    dir = vu0_sub_xyz(moby->position, from);
    dir = vu0_resize_at(&dir, vars->step / count);
    step = dir;
    upgraded = 1;
    for (i = 0; i < count; i++) {
        s32 mode = (s32)rand_range_signed(1.0f, 3.0f);
        f32 fall = rand_range(0.2f, 1.0f);
        s32 life;
        f32 speed;
        s32 texture;
        s32 color;
        u8 *particle;

        velocity = vu0_scale_xyz(current_hero->down, vu0_float_x(-(fall * 0.016666668f)));
        life = rand_int(30, 55);
        speed = rand_range(200.0f, 1000.0f);
        if (random_next_int() & 2) {
            texture = 0x40;
            color = 0;
            speed += speed;
        } else {
            s32 blue = 0x104080;

            texture = 0x50;
            color = 0x7F7F7F;
            if (upgraded) {
                color = blue;
            }
        }
        if (vars->mode == 2) {
            color = color_cycle_get(0);
        }
        particle = particle_spawn_fading_ember(&point, &velocity, life, texture, color, mode, 31500.002f, speed, 1.0f, 0.0f, 0.0f);
        point = vu0_add_xyz(point, step);
        if (particle != 0) {
            particle[2] = *particle_texture_table[23];
            particle[3] = texture == 0x50 ? 0x48 : 0x44;
        }
    }
}
