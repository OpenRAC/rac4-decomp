/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    s32 pad0;
    s32 kind;
    u8 pad8[2];
    u8 alpha;
    u8 lifeByte;
} FlameData;

typedef struct {
    u8 pad0[2];
    u8 sprite;
    u8 type;
    s32 color;
    u8 pad8;
    u8 mode;
    s16 life;
    u8 padC[0x20 - 0xC];
    FlameData data;
    u8 pad2C[0x30 - 0x2C];
    vu0_q velocity;
} Particle;

extern vu0_q D_0022CDC0;
extern u8 D_00223450[2];
extern u8 *D_00295704[];
extern f32 func_00454208(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Particle *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *particle_spawn_smoke_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);


/* Puffs one flame particle at a random spot within radius of point, thrown along the direction
   from the camera, and a glow sprite with it. position is read before it is set, as on the disc:
   only its w is left. */
void func_L15_00503470(vu0_q point, f32 radius) {
    vu0_q position;
    vu0_q velocity;
    f32 camera_yaw, speed, tilt, yaw;
    vu0_q eye;
    vu0_q rise;
    f32 offset, weight;
    Particle *particle;
    FlameData *data;

    eye = D_0022CDC0;
    camera_yaw = func_00454208(vec_x(eye) - vec_x(point), vec_y(eye) - vec_y(point));
    offset = vu0_quad_x(point);
    offset += func_00472F10(0.0f, radius);
    position = vu0_set_x(position, vu0_float_x(offset));
    offset = vu0_quad_y(point);
    offset += func_00472F10(0.0f, radius);
    position = vu0_set_y(position, vu0_float_x(offset));
    offset = vu0_quad_z(point);
    offset += func_00472F10(0.0f, radius);
    position = vu0_set_z(position, vu0_float_x(offset));
    speed = func_00472EB8(radius * 0.5f * (1.2f / 60.0f), radius * (1.2f / 60.0f));
    tilt = func_00472F10(0.0f, 1.3962634f);
    yaw = func_00454328(camera_yaw, func_00472F10(0.0f, 1.5707964f));
    velocity = vu0_from_quad(func_004FF8C0(D_00223450, speed, yaw, tilt));
    rise = vu0_xy_const((s32)0xBC23D70A, 0);
    velocity = vu0_add_xyz(velocity, vu0_join(rise, vu0_z_const(0x3C23D70A)));
    particle = func_00492E68(&position, 0.0f, 1.0f, 1.01f, radius * 210000.0f, -1, &velocity, 0x307F7F7F, 0);
    if (particle != NULL) {
        particle->type = 0x48;
        particle->color = 0x40404040;
        data = &particle->data;
        particle->life = (func_00472E70(0x28, 0x46) * 5 + 2) / 6;
        particle->mode = 0xF4;
        weight = (func_00472E70(1, 10) * 5 + 2) / 6;
        particle->velocity = vu0_set_w(particle->velocity, vu0_w_float(weight));
        data->kind = 3;
        data->alpha = 0x7F;
        data->lifeByte = *(u8 *)&particle->life;
        particle->sprite = *D_00295704[0];
    }
    velocity = vu0_scale_xyz(velocity, vu0_const_x(0x40C00000));
    particle = (Particle *)particle_spawn_smoke_puff(&position, &velocity, 0x40606570, 0x202020, 0x32, 0x2A0,
                         (s32)((func_00472E40(2) + 1680.0001f) * 0.4f), 0);
    if (particle != NULL) {
        particle->mode = 0xF4;
    }
}
