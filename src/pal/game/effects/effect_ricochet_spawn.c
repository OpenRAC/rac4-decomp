/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *moby;
} Hero;

typedef struct {
    vu0_q direction;
    vu0_q velocity;
    u8 pad20[4];
    s32 f24;
    s32 f28;
    Hero *hero;
    f32 f30;
} RicochetVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x76];
    RicochetVars *vars;
    u8 padB0[8];
    void *parent;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern void func_00474368(Moby *, s32, s32);
u8 ricochet_tables_initialized = 0;
extern s32 D_00222480[];
extern s32 D_002224E8[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The scalar product of two vectors, in the x lane. */
static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return sum;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved);

    saved[1] = root;
    return vu0_read_x(root);
}

/* A velocity mirrored at a surface. */
static __inline__ vu0_q mirrored(const vu0_q *velocity, vu0_q normal, vu0_q along) {
    return vu0_add_xyz(vu0_scale_xyz(vu0_scale_xyz(normal, along), vu0_const_x(0xC0000000)), *velocity);
}

/* Spawns an object of class 0x20B6 that bounces off a surface: its velocity is the given one mirrored at the
   normal, at most a sixth of a unit long. Clears the two tables of the effect the first time. */
Moby *effect_ricochet_spawn(vu0_q position, vu0_q velocity, vu0_q normal, Hero *hero, s32 a, f32 c, s32 b) {
    Moby *moby = moby_spawn_pal(0x20B6, 0x40);
    RicochetVars *vars;
    vu0_q along;
    s32 i;

    if (moby == 0) {
        return 0;
    }
    moby->parent = hero->moby;
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->mode_flags |= 1;
    moby->f31 = 0;
    vars = moby->vars;
    func_00474368(moby, 0, -1);
    moby->position = position;
    vars->f24 = a;
    vars->f28 = b;
    vars->direction = unit_of(normal);
    along = dot_x(velocity, vars->direction);
    vars->f30 = c;
    vars->hero = hero;
    vars->velocity = mirrored(&velocity, vars->direction, along);
    if (length_of(vars->velocity) > 0.20000002f) {
        vars->velocity = vu0_resize_at(&vars->velocity, 0.20000002f);
    }
    if (ricochet_tables_initialized == 0) {
        ricochet_tables_initialized = 1;
        for (i = 0; i < 25; i++) {
            D_00222480[i] = 0;
            D_002224E8[i] = 0;
        }
    }
    return moby;
}
