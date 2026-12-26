/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q up;
    vu0_q normal;
    vu0_q points[8];
    u8 padA0[4];
    f32 speed;
    f32 size;
    s16 fAC;
    s16 fAE;
    s32 timer;
    u32 flags;
    f32 scale;
    u8 alpha;
    u8 mask;
    u8 moving;
    u8 padBF;
    f32 fC0;
} EruptionDebrisVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    EruptionDebrisVars *vars;
} Moby;

typedef struct {
    u32 a, b, c, d;
} Params;

typedef struct {
    u8 pad0[0x24];
    f32 speed;
} Shape;

typedef struct {
    u8 pad0[0x24];
    Shape *shape;
    u8 pad28[0x48];
    f32 speed;
} Debris;

f32 eruption_debris_speed_scale = 0.7f;
f32 eruption_debris_min_speed_factor = 0.85f;
f32 eruption_debris_max_speed_factor = 1.55f;
u32 D_0021E66C = 0x402E475C;
u32 D_0021E670 = 0x40045395;
u32 D_0021E674 = 0x405786AE;
u32 D_0021E678 = 0x401473C3;
extern s32 current_level;
extern f32 D_002213EC;
extern s32 D_00222110;
extern Debris *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s32, s32, f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Throws one piece of ground debris up from a point, in the level's ground colour. */
void eruption_debris_throw(Moby *moby, vu0_q *point) {
    EruptionDebrisVars *vars = moby->vars;
    Params params;
    vu0_q position = *point;
    vu0_q velocity;
    Debris *debris;
    f32 speed, yaw, scale;
    s32 color, low, cheap;

    speed = rand_range_pal(3.0f, 5.0f) * 0.020000001f * eruption_debris_speed_scale;
    yaw = rand_angle_pal();
    {
        vu0_q start = vector_from_angles_pal(&D_00222110, speed, yaw, rand_range_pal(0.43633232f, 0.7853982f));
        velocity = start;
    }
    if (vars->moving == 0) {
        f32 rise = fabs_asm(vec_z(velocity));
        rise += rand_range_pal(vars->speed * 2.75f, vars->speed * 3.75f) * 0.020000001f;
        velocity = vu0_set_z(velocity, vu0_float_x(rise));
    } else {
        f32 rise = rand_range_pal(vars->speed * 2.75f, vars->speed * 3.75f) * 0.020000001f;
        velocity = vu0_add_xyz(vu0_scale_xyz(vars->up, vu0_float_x(rise)), velocity);
    }
    scale = 14.6f;
    color = 0;
    switch (current_level) {
    case 32:
        color = rand_below_pal(3) ? 0x96B3B4 : 0x699A9C;
        scale = vars->size;
        break;
    case 41:
        color = rand_below_pal(3) ? 0x605129 : 0x5A523E;
        break;
    case 42:
        color = rand_below_pal(3) ? 0x263438 : 0x273538;
        break;
    }
    low = 0;
    params = (Params){D_0021E66C, D_0021E670, D_0021E674, D_0021E678};
    cheap = 0;
    if (D_002213EC < 0.8f) {
        low = 1;
        if (!(vars->flags & 4) && rand_below_pal(3)) {
            cheap = 1;
        }
    }
    debris = debris_particle_spawn(&position, &velocity, rand_int_pal(100, 125), cheap, low, color, &params, 0, 40, 60, 1.0f, scale);
    if (debris != 0) {
        f32 factor = rand_range_pal(eruption_debris_min_speed_factor, eruption_debris_max_speed_factor);
        debris->speed = debris->shape->speed * factor;
    }
}
