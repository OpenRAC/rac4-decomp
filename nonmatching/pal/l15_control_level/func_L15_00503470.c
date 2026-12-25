/* cflags: -mvu0-use-vf0-vf2 */
/* PAL near miss. MATCH, only with a changed local copy of a vu0.h helper.
 * Check: python3 tools/check_func.py --version pal func_L15_00503470 nonmatching/pal/l15_control_level/func_L15_00503470.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    s32 mode;
    u8 pad8;
    u8 layer;
    u16 count;
    u8 padC[0x20 - 0xC];
    u8 pad20[4];
    s32 kind;
    u8 pad28[2];
    u8 alpha;
    u8 fade;
    u8 pad2C[4];
    vu0_q spin;
} Particle;

extern f32 func_00454208(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Particle *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern Particle *func_00492678(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern vu0_q D_L00_0022CAC0;
extern s32 D_00223220;
extern u8 *D_00298A58[];

/* x and y of a vector in a general register, next to vu0_quad_z: the same code as vec_x and vec_y, but a separate asm
 * with a scratch output. The disc reads x and y of `here` twice; two vec_x (or vec_y) of one vector become one read. */
static __inline__ f32 quad_x(vu0_q v) {
    f32 r;
    vu0_q spare;

    __asm__("mtc1 %2, %0" : "=f"(r), "=&r"(spare) : "r"(v));
    return r;
}

static __inline__ f32 quad_y(vu0_q v) {
    f32 r;
    vu0_q t, spare;

    __asm__("prot3w %1, %3\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t), "=&r"(spare) : "r"(v));
    return r;
}

/* A random count of 60 Hz frames, turned into 50 Hz frames. */
static __inline__ s32 frames(s32 low, s32 high) {
    return (func_00472E70(low, high) * 5 + 2) / 6;
}

/* Puffs one smoke particle and one spark near a point, blown away from the camera.
   The first lane of point is written before the vector is set, as on the disc: its w is what the stack held. */
void func_L15_00503470(vu0_q here, f32 radius) {
    vu0_q point, velocity;
    vu0_q camera;
    Particle *particle;
    f32 heading, speed, tilt, yaw;
    f32 rnd;

    camera = D_L00_0022CAC0;
    heading = func_00454208(vec_x(camera) - vec_x(here), vec_y(camera) - vec_y(here));
    rnd = quad_x(here) + func_00472F10(0.0f, radius);
    point = vu0_set_x(point, vu0_float_x(rnd));
    rnd = quad_y(here) + func_00472F10(0.0f, radius);
    point = vu0_set_y(point, vu0_float_x(rnd));
    rnd = vu0_quad_z(here) + func_00472F10(0.0f, radius);
    point = vu0_set_z(point, vu0_float_x(rnd));
    speed = func_00472EB8(radius * 0.5f * 0.020000001f, radius * 0.020000001f);
    tilt = func_00472F10(0.0f, 1.3962634f);
    yaw = func_00454328(heading, func_00472F10(0.0f, 1.5707964f));
    {
        vu0_q thrown = func_004FF8C0(&D_00223220, speed, yaw, tilt);
        vu0_q xy = vu0_xy_const(0xBC23D70A, 0);
        vu0_q zw = vu0_z_const(0x3C23D70A);

        velocity = thrown;
        velocity = vu0_add_xyz(thrown, vu0_join(xy, zw));
    }
    particle = func_00492E68(&point, 0.0f, 1.0f, 1.01f, radius * 210000.0f, -1, &velocity, 0x307F7F7F, 0);
    if (particle) {
        u8 *data;
        f32 size;

        data = (u8 *)particle + 0x20;
        particle->style = 0x48;
        particle->mode = 0x40404040;
        particle->count = frames(0x28, 0x46);
        particle->layer = 0xF4;
        size = frames(1, 10);
        particle->spin = vu0_set_w(particle->spin, vu0_w_float(size));
        *(s32 *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = ((u8 *)particle)[0xA];
        particle->texture = D_00298A58[91][0];
    }
    velocity = vu0_scale_xyz(velocity, vu0_lit_x(6.0f));
    particle = func_00492678(&point, &velocity, 0x40606570, 0x202020, 0x32, 0x2A0,
                             (s32)(((f32)func_00472E40(2) + 1680.0001f) * 0.4f), 0);
    if (particle) {
        particle->layer = 0xF4;
    }
}
