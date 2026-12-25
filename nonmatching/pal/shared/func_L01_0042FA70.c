/* cflags: -mvu0-use-vf0-vf3 */
/* PAL near miss. BYTES 9/992 (9 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0042FA70 nonmatching/pal/shared/func_L01_0042FA70.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 blend;
    u8 pad4[5];
    u8 group;
} Particle;

typedef struct {
    u8 pad0[0x16C];
    u8 *f16C;
    u8 pad170[0x14];
    u8 *f184;
} Textures;

extern Textures D_00298A58;
extern vu0_q D_00221420[1];
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_0047C6F8(vu0_q, s32, f32);
extern Particle *func_00494418(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Particle *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void func_L01_0042F898(vu0_q *);
extern void func_L01_0042F9B0(vu0_q *);

f32 D_0022140C = 0.3f;
f32 D_00221410 = 1.0f;
u8 D_00221418 = 0x30;
s32 D_0022141C = 2;

static __inline__ s32 above(vu0_q *position, f32 height) {
    return ((f32 *)position)[2] > height + 2.0f;
}

static __inline__ vu0_q sum_of(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

/* Throws drops and sparks around a point, and now and then one of two larger pieces. */
void func_L01_0042FA70(vu0_q position, vu0_q velocity, f32 floor, s32 time, f32 size, f32 spin, s32 chanceA, s32 chanceB,
                       s32 count, s32 range, s32 odds) {
    vu0_q start;
    vu0_q speed;
    vu0_q probe = vu0_set_w(position, vu0_w_float(size + size));
    f32 distance;
    s32 i;

    distance = 128.0f;
    if (range > 0x40) {
        distance = (f32)range;
    }
    if (func_0047C6F8(probe, 0, distance) < 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        s32 group = (range >> 5) * 16 + 2;
        s32 frames = time * 5 + 2;

        func_00473078(&start, size * 0.15f, size * 0.4f);
        speed = vu0_zero_q();
        start = sum_of(&position, &start);
        speed = sum_of(D_00221420, &velocity);
        if (odds == 0 || func_00472E40(odds) != 0) {
            Particle *drop = func_00494418(&start, &speed, frames / 6, 0x808080, func_00472E70(-5, 5), D_00221418, 0,
                                           D_0022140C * size * 210000.0f, D_00221410 * size * 210000.0f,
                                           func_00472EB8(spin * 0.00040000002f, -0.00080000004f), 0);

            if (drop != 0) {
                drop->group = group;
                if (odds == 0 && func_00472E40(D_0022141C) != 0) {
                    drop->texture = D_00298A58.f16C[0];
                    drop->blend = 0x48;
                } else {
                    drop->texture = D_00298A58.f16C[4];
                    drop->blend = func_00472E40(4) ? 0x44 : 0x48;
                }
            }
        } else {
            Particle *spark;

            size *= 0.8f;
            spark = func_00495C00(&start, &speed, frames / 6, func_00472E70(-1, 2), 0x7F407FFF, 0x407FFF,
                                  D_00221410 * size * 210000.0f, D_00221410 * size * 210000.0f,
                                  func_00472EB8(spin * 1.5f, spin), 0);
            if (spark != 0) {
                spark->group = group;
                spark->texture = D_00298A58.f184[3];
            }
        }
    }
    if (floor == -100000.0f || (u8)above(&position, floor)) {
        if (chanceA != 0 && func_00472E40(10 - chanceA) == 0) {
            func_L01_0042F9B0(&position);
        }
        if (chanceB != 0 && func_00472E40(20 - chanceB) == 0) {
            func_L01_0042F898(&position);
        }
    }
}
