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

typedef struct MessagePicture {
    s32 f0;
    u8 pad4[4];
    s64 tex0;
    u8 pad10[0x40];
    u8 f50;
    u8 has_picture;
} MessagePicture;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q pos;
} Moby;

extern MessagePicture message_screen;
extern vu0_q transition_picture_corners[4];
vu0_q *transition_picture_corners_ptr = transition_picture_corners;
extern vu0_q camera_position[];
extern f32 transition_picture_uvs[4][2];
extern s32 D_00221270;
void transition_picture_register_texture(s32, s64 *);
void mem_copy_quadword_pairs(void *, const void *, s32);
void gs_add_register_write(s32, u64, s32);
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
    if (message_screen.has_picture != 0) {
        Quad quad;
        vu0_q rows[4];
        vu0_q matrix[4];
        vu0_q pos;
        vu0_q dir;
        vu0_q xy, zw;
        s32 i;

        transition_picture_register_texture(message_screen.f0, &message_screen.tex0);
        pos = moby->pos;
        {
            s32 k;

            for (k = 3; k != -1; k--) {
            }
        }
        quad.registers[0] = 0;
        quad.registers[1] = message_screen.tex0;
        quad.registers[2] = 0xFF9000000260ULL;
        quad.registers[3] = 0x8000000044ULL;
        mem_copy_quadword_pairs(quad.uv, transition_picture_uvs, 0x20);
        gs_add_register_write(0x47, 0x5360B, 0);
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
            quad.corner[i] = vu0_scale_xyz(transition_picture_corners_ptr[i], vu0_const_x(0x41C80000));
            quad.corner[i] = turned(quad.corner[i], matrix);
        }
        gfx_draw_textured_quad(&D_00221270, &quad, 0, 0);
        gs_add_register_write(0x47, 0x5360B, 0);
    }
}
