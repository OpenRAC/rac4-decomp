/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
} SprayVars;

typedef struct {
    u8 pad00[0xAC];
    SprayVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0[3];
} SprayMoby;

typedef struct {
    u8 pad00[0xD4];
    u8 *xD4;
} SprayParticleTable;

extern SprayParticleTable D_00298958;
extern void func_L01_005900D8(vu0_q *, f32);
extern f32 func_004725D8(f32 a0, f32 a1);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern s32 func_00472590(s32 a0, s32 a1);
extern s32 func_00472560(s32 a0);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Turns a point and a velocity by a matrix. Both stand on one line: the compiler then sees the same vmove.w twice. */
static __inline__ void turn_both(vu0_q *point, vu0_q *velocity, const vu0_q *m) {
    s32 acc;

    *point = vu0_turn_xyz_acc(*point, m, acc); *velocity = vu0_turn_xyz_acc(*velocity, m, acc);
}

/* Throws three spinning sprites out of the moby along its matrix, with random speed, size and colour. */
void func_L01_00417EF0(SprayMoby *moby)
{
    SprayVars *vars = moby->vars;
    vu0_q position;
    vu0_q velocity;
    s32 i;
    u8 *particle;

    for (i = 0; i < 3; i++) {
        s32 color;
        s32 life;
        f32 size;
        f32 scale;
        f32 spread;

        func_L01_005900D8(&position, 0.4f);
        position = vu0_set_zf(position, vec_x(position));
        scale = func_004725D8(0.033333335f, 0.033333335f);
        velocity = vu0_scale_xyz(position, vu0_float_x(scale));
        spread = func_004725D8(0.0f, 30.0f);
        position = vu0_set_x(position, vu0_float_x(spread));
        turn_both(&position, &velocity, moby->fC0);
        position = vu0_add_xyz(position, vars->f10);
        color = func_00453C68(0x80804020, 0x80808080, func_004725D8(0.0f, 1.0f));
        life = func_00472590(50, 70);
        size = func_004725D8(0.35f, 0.625f);
        particle = func_00494FC8(&position, &velocity, life, func_00472590(-2, 2), color, color & 0xFFFFFF,
                                 size * 210000.0f, 52500.0f, 0.3f, 0);
        if (particle != NULL) {
            particle[2] = D_00298958.xD4[0];
            particle[3] = func_00472560(3) ? 0x48 : 0x44;
        }
    }
}
