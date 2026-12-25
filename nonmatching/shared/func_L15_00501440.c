/* Not matching yet: SIZE ours 804 / disc 816 (tools/try_func.py func_L15_00501440 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* z of a vector in a general register, with pexew. */
static __inline__ f32 quad_z(vu0_q v) {
    f32 r;
    vu0_q spare, t;

    __asm__("pexew %1, %3\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t), "=&r"(spare) : "r"(v));
    return r;
}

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

extern vu0_q D_0022CCC0;
extern vu0_q D_00223350;
extern u8 *D_00295604[];
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Particle *func_00492368(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern u8 *func_00491B88(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* Puffs one flame particle at a random spot within radius of point, thrown along the direction
   from the camera, and a glow sprite with it. position is read before it is set, as on the disc:
   only its w is left. */
void func_L15_00501440(vu0_q point, f32 radius) {
    vu0_q position;
    vu0_q velocity;
    f32 camera_yaw, speed, tilt, yaw;
    vu0_q eye;
    f32 offset;
    Particle *particle;
    u8 *glow;
    FlameData *data;

    eye = D_0022CCC0;
    camera_yaw = func_004539F0(vec_x(eye) - vec_x(point), vec_y(eye) - vec_y(point));
    offset = vec_x(point) + func_00472630(0.0f, radius);
    position = vu0_set_x(position, vu0_float_x(offset));
    offset = vec_y(point) + func_00472630(0.0f, radius);
    position = vu0_set_y(position, vu0_float_x(offset));
    offset = quad_z(point) + func_00472630(0.0f, radius);
    position = vu0_set_z(position, vu0_float_x(offset));
    speed = func_004725D8(radius * 0.5f * 0.016666668f, radius * 0.016666668f);
    tilt = func_00472630(0.0f, 1.3962634f);
    yaw = func_00453B10(camera_yaw, func_00472630(0.0f, 1.5707964f));
    velocity = func_004FE850(&D_00223350, speed, yaw, tilt);
    velocity = vu0_add_xyz(velocity, vu0_join(vu0_xy_const((s32)0xBC23D70A, 0), vu0_z_const(0x3C23D70A)));
    particle = func_00492368(&position, 0.0f, 1.0f, 1.01f, radius * 210000.0f, -1, &velocity, 0x307F7F7F, 0);
    if (particle != NULL) {
        particle->type = 0x48;
        particle->color = 0x40404040;
        data = &particle->data;
        particle->life = func_00472590(0x28, 0x46);
        particle->mode = 0xF4;
        offset = func_00472590(1, 10);
        particle->velocity = vu0_set_w(particle->velocity, vu0_w_float(offset));
        data->kind = 3;
        data->alpha = 0x7F;
        data->lifeByte = *(u8 *)&particle->life;
        particle->sprite = *D_00295604[0];
    }
    velocity = vu0_scale_xyz(velocity, vu0_const_x(0x40C00000));
    glow = func_00491B88(&position, &velocity, 0x40606570, 0x202020, 0x32, 0x2A0,
                         (s32)((func_00472560(2) + 1680.0001f) * 0.4f), 0);
    if (glow != NULL) {
        glow[9] = 0xF4;
    }
}
