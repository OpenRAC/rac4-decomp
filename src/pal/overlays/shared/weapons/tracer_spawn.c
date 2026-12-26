/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x26E4];
    s32 inventory;
} Hero;

typedef struct {
    vu0_q velocity;
    u8 p10[0x28 - 0x10];
    s32 f28;
    f32 damage;
    u8 p30[0x48 - 0x30];
    s16 f48;
    u8 f4A;
    u8 p4B[0x54 - 0x4B];
    s32 color_index;
    u8 p58[0x60 - 0x58];
    s32 f60;
    u8 p64[0x70 - 0x64];
    vu0_q start_position;
    vu0_q f80;
    vu0_q direction;
    f32 length;
    u8 pA4[0xB0 - 0xA4];
    Hero *hero;
} TracerVars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 mode_flags;
    u8 p36[0xA8 - 0x36];
    void (*update_function)(void *);
    TracerVars *vars;
    u8 pB0[0xB8 - 0xB0];
    void *owner;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern void tracer_update(void *);
extern s32 weapon_get_level_pal(s32, s32);
extern void moby_delete_pal(Moby *);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Fires a shot of a player's weapon from pos along a velocity and returns it; without a player it is removed again. */
Moby *tracer_spawn(vu0_q pos, vu0_q velocity, void *owner, Hero *hero, f32 damage) {
    Moby *shot = moby_spawn_pal(0x1B35, 0xC0);
    TracerVars *vars;
    vu0_q direction;
    f32 length;

    if (shot != 0) {
        shot->state = 0;
        shot->f30 = 0xFF;
        shot->f32 = 0xFF;
        shot->f31 = 1;
        shot->owner = owner;
        shot->mode_flags |= 0x41;
        shot->update_function = tracer_update;
        vars = shot->vars;
        vars->velocity = velocity;
        length = length_of(velocity);
        vars->length = length;
        direction = vu0_scale_xyz(vars->velocity, vu0_float_x(1.0f / length));
        vars->direction = direction;
        vars->start_position = pos;
        vars->f80 = vu0_add_xyz(pos, vu0_scale_xyz(direction, vu0_const_x(0x3D4CCCCD)));
        shot->pos = vu0_add_xyz(pos, vu0_scale_xyz(direction, vu0_const_x(0x3DCCCCCD)));
        vars->color_index = -1;
        vars->f48 = 0x11;
        vars->f28 = 0x800;
        vars->damage = damage;
        vars->hero = hero;
        vars->f4A = 0;
        if (vars->hero != 0 && weapon_get_level_pal(vars->hero->inventory, 9) >= 0x62) {
            vars->f60 = 2;
        }
        if (hero == 0) {
            moby_delete_pal(shot);
            return 0;
        }
    }
    return shot;
}
