/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Quad {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct Texture {
    s32 f0;
    u8 pad4[4];
    s64 f8;
    u8 pad10[0x40];
    u8 f50;
    u8 f51;
} Texture;

typedef struct Moby {
    vu0_q f0;
    vu0_q pos;
} Moby;

extern Texture D_003289E8;
extern vu0_q D_003DBFF0[4];
vu0_q *D_002209B0 = D_003DBFF0;
extern vu0_q camera_position[];
extern f32 D_003DC030[4][2];
extern s32 D_00221270;
void func_004F3440(s32, s64 *);
void func_004537D0(void *, const void *, s32);
void func_004E7990(s32, u64, s32);
void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* Draws the recorded picture on a quad at an object's place, turned to the camera. */
void transition_picture_quad_draw(Moby *moby) {
    if (D_003289E8.f51 != 0) {
        Quad quad;
        vu0_q rows[4];
        vu0_q matrix[4];
        vu0_q pos;
        vu0_q dir;
        vu0_q xy, zw;
        s32 i;

        func_004F3440(D_003289E8.f0, &D_003289E8.f8);
        pos = moby->pos;
        {
            s32 k;

            for (k = 3; k != -1; k--) {
            }
        }
        quad.registers[0] = 0;
        quad.registers[1] = D_003289E8.f8;
        quad.registers[2] = 0xFF9000000260ULL;
        quad.registers[3] = 0x8000000044ULL;
        func_004537D0(quad.uv, D_003DC030, 0x20);
        func_004E7990(0x47, 0x5360B, 0);
        dir = vu0_sub_xyz(camera_position[0], pos);
        dir = unit_of(dir);
        xy = vu0_pair_const_q(0, 0);
        zw = vu0_pair_const_q(0xBF800000, 0);
        rows[0] = vu0_join(xy, zw);
        rows[1] = dir;
        rows[2] = vu0_cross_xyz(rows[0], dir, rows[0]);
        vu0_store_unit(&rows[3]);
        matrix[0] = rows[2];
        matrix[1] = rows[1];
        matrix[2] = vu0_scale_xyz(rows[0], vu0_const_x(0xBF800000));
        matrix[3] = pos;
        for (i = 0; i < 4; i++) {
            quad.color[i] = 0x80808080;
            quad.corner[i] = vu0_scale_xyz(D_002209B0[i], vu0_const_x(0x41C80000));
            quad.corner[i] = turned(quad.corner[i], matrix);
        }
        gfx_draw_textured_quad(&D_00221270, &quad, 0, 0);
        func_004E7990(0x47, 0x5360B, 0);
    }
}
