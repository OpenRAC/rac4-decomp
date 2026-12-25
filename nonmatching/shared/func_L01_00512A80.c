/* Not matching yet: BYTES 65/1016 (26 words differ) (tools/try_func.py func_L01_00512A80 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[5];
    u8 layer;
} Particle;

extern void func_0046C880(Moby *, s32, vu0_q *);
extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern Particle *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Particle *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern s32 D_00220438[2];
extern s32 D_00222B28;
extern s32 D_00222B10;
extern u8 *D_00298958[];

/* The sum of all four lanes of two vectors. */
static __inline__ vu0_q sum(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Blows two bursts of exhaust from joint 3 while the target is in reach: eight sparks and one puff each. */
void func_L01_00512A80(Moby *moby) {
    vu0_q m[4];
    vu0_q offset[1], position, from, velocity, puff, drift;
    Particle *particle, *spark;
    f32 back, side;
    s32 n, i;
    s32 acc;

    if (moby == 0)
        return;
    back = -6.0f;
    side = 1.5f;
    for (n = 0; n < 2; n++) {
        side -= n * 3.0f;
        func_0046C880(moby, 3, m);
        position = vu0_join(vu0_pair_mixed(back, side), vu0_z_const(0x3E99999A));
        offset[0] = vu0_turn4_acc(position, m, &acc);
        position = offset[0];
        position = sum(offset[0], moby->position);
        if (func_00452D98(&D_00222B28, &position, 128.0f, 2.0f) != 1)
            return;
        for (i = 0; i < 8; i++) {
            f32 a = func_004725D8(-0.5f, 0.5f);
            f32 b = func_004725D8(-1.3f, 1.3f);
            offset[0] = vu0_turn4_acc(vu0_join(vu0_pair_mixed(0.0f, a), vu0_z_float_q(b)), m, &acc);
            from = sum(position, offset[0]);
            velocity = vu0_pack(vu0_pair_const(0xBE088889, 0), vu0_zw_const(0));
            offset[0] = vu0_turn4_acc(velocity, m, &acc);
            velocity = offset[0];
            D_00220438[0] |= 1;
            func_0044D2B8(&D_00222B10, 1, 1, 1);
            spark = func_L00_00617B48(&from, &velocity, func_00472590(15, 40), 0xFF404050, 30, 0xFF, 0xFF,
                                         105000.0f, 0.0f, 0.0f, 2);
            if (spark)
                spark->layer = 0xF2;
        }
        for (i = 0; i < 1; i++) {
            f32 a = func_004725D8(-0.3f, 0.3f);
            f32 b = func_004725D8(-1.0f, 1.0f);
            offset[0] = vu0_turn4_acc(vu0_join(vu0_pair_mixed(0.0f, a), vu0_z_float_q(b)), m, &acc);
            puff = sum(position, offset[0]);
            drift = vu0_pack(vu0_pair_const(0xBD4CCCCE, 0), vu0_zw_const(0));
            offset[0] = vu0_turn4_acc(drift, m, &acc);
            drift = offset[0];
            particle = func_00494FC8(&puff, &drift, func_00472590(15, 25), 1, 0x80305070, 0x00303030,
                                     147000.0f, 315000.0f, 0.0f, 1);
            if (particle) {
                particle->style = 0x48;
                {
                    u8 texture = D_00298958[97][0xE];
                    particle->layer = 0xF2;
                    particle->texture = texture;
                }
            }
        }
    }
}
