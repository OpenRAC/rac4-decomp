/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x67 - 0x20];
    u8 f67;
    u8 pad68[2];
    u16 age;
    u8 pad6C[0xAC - 0x6C];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    s32 sound;
    s32 damage;
} Vars;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[5];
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

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *owner;
} Sound;

extern s32 func_004E1978(Moby *, s16);
extern s32 func_004E2038(s32, s32, Moby *, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_004742D8(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern vu0_q func_004FE850(void *, f32, f32, f32);
extern Particle *func_00492368(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern s32 func_00472590(s32, s32);
extern Sound *func_00453EB0(s16);
extern void func_004E1AE8(s32);
extern void func_0046BDD0(Moby *);
extern vu0_q D_002301C0;
extern s32 D_002239D0;
extern u8 *D_00298958[];

/* Burns a moby: keeps its sound, settles it on the ground, hurts what it touches and puffs smoke until it dies.
   The first lane of point is written before the vector is set, as on the disc: its w is what the stack held. */
void func_L01_004E4550(Moby *moby) {
    Vars *vars;
    f32 height;
    vu0_q point, velocity;
    vu0_q here, camera;
    Particle *particle;
    f32 heading, speed, tilt, yaw;
    f32 radius;
    f32 rnd;
    f32 first;
    s32 sign, i;

    moby->age++;
    vars = moby->vars;
    if (moby->f67 && !func_004E1978(moby, vars->sound))
        vars->sound = func_004E2038(39, 4, moby, 0x20BE);
    sign = 1;
    radius = 0.75f;
    {
        f32 ground = func_00473FE8(moby->position, 0, 0, 0.5f, 32.0f);
        height = vu0_lane_z(moby->position);
        func_004757A0(&height, ground, 0.083333336f);
    }
    moby->position = vu0_set_z(moby->position, vu0_load_x(height));
    func_004742D8(moby, moby->position, 1, 0, radius, (f32)vars->damage, 1.0f, 1, 0);
    here = moby->position;
    camera = D_002301C0;
    heading = func_004539F0(vec_x(camera) - vec_x(here), vec_y(camera) - vec_y(here));
    for (i = 0; i < 1; i++) {
        sign = -sign;
        first = vec_x(here) + func_00472630(0.0f, 0.2625f);
        point = vu0_set_x(point, vu0_float_x(first));
        rnd = vec_y(here) + func_00472630(0.0f, 0.2625f);
        point = vu0_set_y(point, vu0_float_x(rnd));
        rnd = vec_z(here) + func_00472630(0.0f, 0.2625f);
        point = vu0_set_z(point, vu0_float_x(rnd));
        speed = func_004725D8(radius * 1.5f * (1.0f / 60.0f), radius * 15.0f * (1.0f / 60.0f));
        tilt = func_00472630(0.0f, 1.3962634f);
        yaw = func_00453B10(heading, func_00472630(0.0f, 1.5707964f));
        velocity = func_004FE850(&D_002239D0, speed, yaw, tilt);
        particle = func_00492368(&point, 0.0f, 1.0f, 1.01f, radius * 2.5f * 210000.0f, sign, &velocity,
                                 0x70804020, 0);
        if (particle) {
            u8 *data;
            f32 size;

            data = (u8 *)particle + 0x20;
            particle->style = 0x48;
            particle->count = 10;
            particle->layer = 100;
            size = func_00472590(1, 10);
            particle->spin = vu0_set_w(particle->spin, vu0_w_float(size));
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            data[0xB] = ((u8 *)particle)[0xA];
            particle->texture = D_00298958[92][0];
        }
    }
    if (moby->age >= 0x169) {
        Sound *sound = func_00453EB0(vars->sound);
        if (sound && moby == sound->owner && sound->f10) {
            func_004E1AE8(vars->sound);
            vars->sound = -1;
        }
        func_0046BDD0(moby);
    }
}
