/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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

extern s32 D_0021E824, D_0021E828;
f32 D_00221DF0[2] = {1.5f, 2.0f};
f32 D_00221DF8[2] = {3.0f, 4.0f};
f32 D_00221E28[2] = {1.0f, 4.0f};
f32 D_00221E30[2] = {0.1f, 0.3f};
s32 D_00221E38[2] = {0x70002080, 0x7000FFFF};
s32 D_00221E40[2] = {0x1E, 0x5A};
f32 D_00221E48[2] = {0.1f, 0.75f};
extern s32 D_00221E50;
extern vu0_q D_00221E60;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern u8 *particle_spawn_type_3c(vu0_q, vu0_q, s32, f32, s32, u8, s32, s32, s32);

/* Moves the four sparks of the moby on and now and then throws a new one from a point of a circle around it, along its
 * up axis. place is read before it is set, as on the disc: only its w is left. */
void func_L01_004B0F78(Moby *moby) {
    f32 pair[2];
    vu0_q place, speed, from, way;
    s32 i, count, color, vf15;
    Vars *vars;
    f32 angle, radius, size;

    if (D_0021E824 == 0 && D_0021E828 == 1) {
        return;
    }
    vars = moby->vars;
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->rate[i];
        if (vars->phase[i] >= 1.0f) {
            vars->phase[i] = 0.0f;
            vars->rate[i] = rand_range(D_00221DF0[0], D_00221DF0[1]) * 0.016666668f;
            vars->height[i] = rand_range(D_00221DF8[0], D_00221DF8[1]);
        }
    }
    if (rand_below(D_00221E50) == 0) {
        return;
    }
    way = D_00221E60;
    way = vu0_set_z(way, vu0_float_x(rand_range(D_00221E28[0], D_00221E28[1]) * 0.016666668f));
    speed = vu0_turn(way, moby->matrix);
    angle = rand_angle();
    radius = rand_range(D_00221E48[0], D_00221E48[1]);
    vu0_sin_cos(angle, pair, vf15);
    place = vu0_set_xyz(place, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    from = vu0_add_xyz(vu0_turn(place, moby->matrix), moby->position);
    count = rand_int(D_00221E40[0], D_00221E40[1]);
    size = rand_range(D_00221E30[0], D_00221E30[1]);
    color = rand_below(2) ? D_00221E38[0] : D_00221E38[1];
    particle_spawn_type_3c(from, speed, color, size, count, rand_below(0xFF), 0, 0x40, 0);
}
