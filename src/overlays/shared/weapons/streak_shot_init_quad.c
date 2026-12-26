/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    vu0_q corner[4];
    u8 pad40[0x10];
    s32 f50, f54;
    f32 f58;
    s32 f5C, f60;
    f32 f64, f68, f6C;
    u64 f70;
    u8 pad78[8];
    u64 f80;
} TexturedQuad;

/* Initialises a textured quad: its four corners, texture rectangle and packet tag. */
void streak_shot_init_quad(TexturedQuad *quad) {
    {
        vu0_q low = vu0_const_x(0xBF800000);
        vu0_q high = vu0_const_x(0x3F800000);
        quad->corner[0] = vu0_set_z(quad->corner[0], low);
        quad->corner[1] = vu0_set_z(quad->corner[1], high);
        quad->corner[2] = vu0_set_z(quad->corner[2], low);
        quad->corner[3] = vu0_set_z(quad->corner[3], high);
    }
    {
        vu0_q low = vu0_const_x(0xBF800000);
        vu0_q high = vu0_const_x(0x3F800000);
        quad->corner[0] = vu0_set_y(quad->corner[0], low);
        quad->corner[1] = vu0_set_y(quad->corner[1], low);
        quad->corner[2] = vu0_set_y(quad->corner[2], high);
        quad->corner[3] = vu0_set_y(quad->corner[3], high);
    }
    {
        vu0_q zero = vu0_const_x(0);
        quad->corner[0] = vu0_set_x(quad->corner[0], zero);
        quad->corner[1] = vu0_set_x(quad->corner[1], zero);
        quad->corner[2] = vu0_set_x(quad->corner[2], zero);
        quad->corner[3] = vu0_set_x(quad->corner[3], zero);
    }
    quad->f80 = 0x0000FF9000000260LL;
    {
        vu0_q one = vu0_w_const(0x3F80);
        quad->corner[3] = vu0_set_w(quad->corner[3], one);
        /* FAKEMATCH: the same value is stored a second time; the reload pass deletes this store. Until then it stands between the last
         * stores of corners 3 and 0, so that corner 0 lives as long as corner 3 and local-alloc gives corner 3 $vf7 and corner 0 $vf8. */
        quad->f80 = 0x0000FF9000000260LL;
        quad->corner[0] = vu0_set_w(quad->corner[0], one);
        quad->corner[1] = vu0_set_w(quad->corner[1], one);
        quad->corner[2] = vu0_set_w(quad->corner[2], one);
    }
    quad->f70 = 0;
    quad->f50 = 0;
    quad->f54 = 0;
    quad->f58 = 1.0f;
    quad->f5C = 0;
    quad->f60 = 0;
    quad->f64 = 1.0f;
    quad->f68 = 1.0f;
    quad->f6C = 1.0f;
}
