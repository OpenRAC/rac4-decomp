/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    f32 height[4];
    f32 phase[4];
    f32 rate[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern s32 D_0021EE54, D_0021EE58;
f32 D_L01_00221EA0[2] = {1.5f, 2.0f};
f32 D_L01_00221EA8[2] = {3.0f, 4.0f};
f32 D_L01_00221ED8[2] = {1.0f, 4.0f};
f32 D_L01_00221EE0[2] = {0.1f, 0.3f};
s32 D_L01_00221EE8[2] = {0x70002080, 0x7000FFFF};
s32 D_L01_00221EF0[2] = {0x1E, 0x5A};
f32 D_L01_00221EF8[2] = {0.1f, 0.75f};
extern s32 D_L01_00221F00;
extern vu0_q D_L01_00221F10;
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern u8 *particle_spawn_type_3c(vu0_q, vu0_q, s32, f32, s32, u8, s32, s32, s32);

/* Moves the four sparks of the moby on and now and then throws a new one from a point of a circle around it, along its
 * up axis. place is read before it is set, as on the disc: only its w is left. */
void func_L01_004B2A90(Moby *moby) {
    f32 pair[2];
    vu0_q place, speed, from, way;
    s32 i, count, color, vf15;
    Vars *vars;
    f32 angle, radius, size;

    if (D_0021EE54 == 0 && D_0021EE58 == 1) {
        return;
    }
    vars = moby->vars;
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->rate[i];
        if (vars->phase[i] >= 1.0f) {
            vars->phase[i] = 0.0f;
            vars->rate[i] = func_00472EB8(D_L01_00221EA0[0], D_L01_00221EA0[1]) * 0.020000001f;
            vars->height[i] = func_00472EB8(D_L01_00221EA8[0], D_L01_00221EA8[1]);
        }
    }
    if (func_00472E40(D_L01_00221F00) == 0) {
        return;
    }
    way = D_L01_00221F10;
    way = vu0_set_z(way, vu0_float_x(func_00472EB8(D_L01_00221ED8[0], D_L01_00221ED8[1]) * 0.020000001f));
    speed = vu0_turn(way, moby->matrix);
    angle = func_00472F70();
    radius = func_00472EB8(D_L01_00221EF8[0], D_L01_00221EF8[1]);
    vu0_sin_cos(angle, pair, vf15);
    place = vu0_set_xyz(place, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    from = vu0_add_xyz(vu0_turn(place, moby->matrix), moby->position);
    count = (func_00472E70(D_L01_00221EF0[0], D_L01_00221EF0[1]) * 5 + 2) / 6;
    size = func_00472EB8(D_L01_00221EE0[0], D_L01_00221EE0[1]);
    color = func_00472E40(2) ? D_L01_00221EE8[0] : D_L01_00221EE8[1];
    particle_spawn_type_3c(from, speed, color, size, count, func_00472E40(0xFF), 0, 0x40, 0);
}
