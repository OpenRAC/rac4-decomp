/* Not matching yet: BYTES 156/988 (74 words differ) (tools/try_func.py func_L01_00531AD8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x70];
    s32 state;
    u8 pad74[0x1F0 - 0x74];
    Moby *f1F0;
    u8 pad1F4[4];
    Moby *f1F8;
} Arena;

typedef struct {
    u8 pad00[2];
    u8 sprite;
    u8 blend;
    u8 pad04[5];
    u8 f9;
} Part;

typedef struct {
    u8 pad00[0x184];
    u8 *f184;
} Sprites;

extern Arena D_0023F600;
extern s32 D_00220438;
extern u8 D_00222B10[];
extern Sprites D_00298958;

extern void func_0046C880(Moby *, s32, vu0_q *);
extern f32 func_004725D8(f32, f32);
extern void func_0044D2B8(u8 *, s32, s32, s32);
extern s32 func_00472590(s32, s32);
extern Part *func_L00_00617B48(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Part *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* Throws sparks and smoke from both sides of the arena's marked moby. */
void func_L01_00531AD8(void) {
    Moby *moby = D_0023F600.state == 0xB ? D_0023F600.f1F8 : D_0023F600.f1F0;
    s32 i, j;
    f32 side;

    if (moby != 0) {
        side = 1.5f;
        for (i = 0; i < 2; i++) {
            vu0_q m[4];
            vu0_q v[6];
            s32 acc;

            side -= (i * 2) * 1.5f;
            func_0046C880(moby, 3, m);
            {
                u64 xy = vu0_pair_floats(-5.8f, side);
                v[0] = vu0_turn4(vu0_join(xy, vu0_zw_const(0x3E99999A)), m);
            }
            v[5] = vu0_add(v[0], moby->position);
            for (j = 9; j >= 0; j--) {
                f32 a, b;
                Part *part;

                a = func_004725D8(-0.5f, 0.5f);
                b = func_004725D8(-1.3f, 1.3f);
                v[0] = vu0_turn4_acc(vu0_join(vu0_zero_and_y(a), vu0_z_float_q(b)), m, &acc);
                v[2] = vu0_join(vu0_xy_const(0xBE088889, 0), vu0_z_const(0));
                v[1] = vu0_add(v[5], v[0]);
                v[0] = vu0_turn4_acc(v[2], m, &acc);
                v[2] = v[0];
                D_00220438 |= 1;
                func_0044D2B8(D_00222B10, 1, 1, 1);
                part = func_L00_00617B48(&v[1], &v[2], func_00472590(0xF, 0x28), 0xFF404050, 0x1E, 0xFF, 0xFF, 105000.0f, 0.0f, 0.0f, 2);
                if (part != 0) {
                    part->f9 = 0xF2;
                }
            }
            for (j = 3; j >= 0; j--) {
                f32 a, b;
                Part *part;

                a = func_004725D8(-0.5f, 0.5f);
                b = func_004725D8(-1.3f, 1.3f);
                v[0] = vu0_turn4_acc(vu0_join(vu0_zero_and_y(a), vu0_z_float_q(b)), m, &acc);
                v[4] = vu0_join(vu0_xy_const(0xBD4CCCCE, 0), vu0_z_const(0));
                v[3] = vu0_add(v[5], v[0]);
                v[0] = vu0_turn4_acc(v[4], m, &acc);
                v[4] = v[0];
                part = func_00494FC8(&v[3], &v[4], func_00472590(0x46, 0x64), 1, 0x80305070, 0x303030, 1, 210000.0f, 420000.0f, 0.0f);
                if (part != 0) {
                    part->blend = 0x48;
                    part->sprite = D_00298958.f184[0xE];
                    part->f9 = 0xF2;
                }
            }
        }
    }
}
