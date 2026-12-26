/* cflags: @divpad -G16 -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* a texture coordinate */
typedef struct {
    f32 u, v;
} Uv;

/* the moby whose bones carry the strips */
typedef struct {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0xD];
    u8 visible;
} Owner;

typedef struct {
    u8 pad000[0x170];
    Owner *owner;
    u8 pad174[0x44];
    f32 length_boost;
    u8 pad1BC[0xBD8];
    f32 turn_bias;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* the arrays that the strip drawing calls read */
typedef struct {
    vu0_q *pos;
    u32 *col;
    Uv *uv;
} Buf;

extern Buf quad_corners;
extern s32 game_frame_count;
extern vu0_q owner_jet_strips_offset;
vu0_q *owner_jet_strips_offset_ptr = &owner_jet_strips_offset;

extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/*
 * The corners of the four strips, as the bits of x, y and z. The asm of equal words is shared only between macros of one source line,
 * so each strip stays one macro.
 */
#define V(n, x, y, z) D_00222B10.pos[n] = pcpyld_asm(vu0_z_const(z), vu0_xy_const_q(x, y));
/* the first short strip:
 *    0  (-1, -2.6, 1.4)
 *    1  (-10, -2.6, 1.4)
 *    2  (-1, 2, 1.4)
 *    3  (-10, 2, 1.4)
 *    4  (-1, 2, 1.4)
 *    5  (-10, 2, 1.4)
 *    6  (-1, 0.9, -3)
 *    7  (-10, 0.9, -3)
 *    8  (-1, 0.9, -3)
 *    9  (-10, 0.9, -3)
 *   10  (-1, -2.6, 1.4)
 *   11  (-10, -2.6, 1.4) */
#define VERTS_0 \
    V(0, 0xBF800000, 0xC0266666, 0x3FB33333) \
    V(1, 0xC1200000, 0xC0266666, 0x3FB33333) \
    V(2, 0xBF800000, 0x40000000, 0x3FB33333) \
    V(3, 0xC1200000, 0x40000000, 0x3FB33333) \
    V(4, 0xBF800000, 0x40000000, 0x3FB33333) \
    V(5, 0xC1200000, 0x40000000, 0x3FB33333) \
    V(6, 0xBF800000, 0x3F666666, 0xC0400000) \
    V(7, 0xC1200000, 0x3F666666, 0xC0400000) \
    V(8, 0xBF800000, 0x3F666666, 0xC0400000) \
    V(9, 0xC1200000, 0x3F666666, 0xC0400000) \
    V(10, 0xBF800000, 0xC0266666, 0x3FB33333) \
    V(11, 0xC1200000, 0xC0266666, 0x3FB33333)
/* the second one, its mirror image:
 *    0  (-1, 2.6, 1.4)
 *    1  (-10, 2.6, 1.4)
 *    2  (-1, -2, 1.4)
 *    3  (-10, -2, 1.4)
 *    4  (-1, -2, 1.4)
 *    5  (-10, -2, 1.4)
 *    6  (-1, -0.9, -3)
 *    7  (-10, -0.9, -3)
 *    8  (-1, -0.9, -3)
 *    9  (-10, -0.9, -3)
 *   10  (-1, 2.6, 1.4)
 *   11  (-10, 2.6, 1.4) */
#define VERTS_1 \
    V(0, 0xBF800000, 0x40266666, 0x3FB33333) \
    V(1, 0xC1200000, 0x40266666, 0x3FB33333) \
    V(2, 0xBF800000, 0xC0000000, 0x3FB33333) \
    V(3, 0xC1200000, 0xC0000000, 0x3FB33333) \
    V(4, 0xBF800000, 0xC0000000, 0x3FB33333) \
    V(5, 0xC1200000, 0xC0000000, 0x3FB33333) \
    V(6, 0xBF800000, 0xBF666666, 0xC0400000) \
    V(7, 0xC1200000, 0xBF666666, 0xC0400000) \
    V(8, 0xBF800000, 0xBF666666, 0xC0400000) \
    V(9, 0xC1200000, 0xBF666666, 0xC0400000) \
    V(10, 0xBF800000, 0x40266666, 0x3FB33333) \
    V(11, 0xC1200000, 0x40266666, 0x3FB33333)
/* the first ring:
 *    0  (0, -8, -1.8)
 *    1  (-9, -8, -1.8)
 *    2  (0, -6.8, -6.1)
 *    3  (-9, -6.8, -6.1)
 *    4  (0, -6.8, -6.1)
 *    5  (-9, -6.8, -6.1)
 *    6  (0, 6.8, -6.1)
 *    7  (-9, 6.8, -6.1)
 *    8  (0, 6.8, -6.1)
 *    9  (-9, 6.8, -6.1)
 *   10  (0, 8, -1.8)
 *   11  (-9, 8, -1.8)
 *   12  (0, 8, -1.8)
 *   13  (-9, 8, -1.8)
 *   14  (0, 3.1, 5.2)
 *   15  (-9, 3.1, 5.2)
 *   16  (0, 3.1, 5.2)
 *   17  (-9, 3.1, 5.2)
 *   18  (0, -3.1, 5.2)
 *   19  (-9, -3.1, 5.2)
 *   20  (0, -3.1, 5.2)
 *   21  (-9, -3.1, 5.2)
 *   22  (0, -8, -1.8)
 *   23  (-9, -8, -1.8) */
#define VERTS_2 \
    V(0, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(1, 0xC1100000, 0xC1000000, 0xBFE66666) \
    V(2, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(3, 0xC1100000, 0xC0D9999A, 0xC0C33333) \
    V(4, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(5, 0xC1100000, 0xC0D9999A, 0xC0C33333) \
    V(6, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(7, 0xC1100000, 0x40D9999A, 0xC0C33333) \
    V(8, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(9, 0xC1100000, 0x40D9999A, 0xC0C33333) \
    V(10, 0x00000000, 0x41000000, 0xBFE66666) \
    V(11, 0xC1100000, 0x41000000, 0xBFE66666) \
    V(12, 0x00000000, 0x41000000, 0xBFE66666) \
    V(13, 0xC1100000, 0x41000000, 0xBFE66666) \
    V(14, 0x00000000, 0x40466666, 0x40A66666) \
    V(15, 0xC1100000, 0x40466666, 0x40A66666) \
    V(16, 0x00000000, 0x40466666, 0x40A66666) \
    V(17, 0xC1100000, 0x40466666, 0x40A66666) \
    V(18, 0x00000000, 0xC0466666, 0x40A66666) \
    V(19, 0xC1100000, 0xC0466666, 0x40A66666) \
    V(20, 0x00000000, 0xC0466666, 0x40A66666) \
    V(21, 0xC1100000, 0xC0466666, 0x40A66666) \
    V(22, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(23, 0xC1100000, 0xC1000000, 0xBFE66666)
/* the second ring, a little longer:
 *    0  (0, -8, -1.8)
 *    1  (-11, -8, -1.8)
 *    2  (0, -6.8, -6.1)
 *    3  (-11, -6.8, -6.1)
 *    4  (0, -6.8, -6.1)
 *    5  (-11, -6.8, -6.1)
 *    6  (0, 6.8, -6.1)
 *    7  (-11, 6.8, -6.1)
 *    8  (0, 6.8, -6.1)
 *    9  (-11, 6.8, -6.1)
 *   10  (0, 8, -1.8)
 *   11  (-11, 8, -1.8)
 *   12  (0, 8, -1.8)
 *   13  (-11, 8, -1.8)
 *   14  (0, 3.1, 5.2)
 *   15  (-11, 3.1, 5.2)
 *   16  (0, 3.1, 5.2)
 *   17  (-11, 3.1, 5.2)
 *   18  (0, -3.1, 5.2)
 *   19  (-11, -3.1, 5.2)
 *   20  (0, -3.1, 5.2)
 *   21  (-11, -3.1, 5.2)
 *   22  (0, -8, -1.8)
 *   23  (-11, -8, -1.8) */
#define VERTS_3 \
    V(0, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(1, 0xC1300000, 0xC1000000, 0xBFE66666) \
    V(2, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(3, 0xC1300000, 0xC0D9999A, 0xC0C33333) \
    V(4, 0x00000000, 0xC0D9999A, 0xC0C33333) \
    V(5, 0xC1300000, 0xC0D9999A, 0xC0C33333) \
    V(6, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(7, 0xC1300000, 0x40D9999A, 0xC0C33333) \
    V(8, 0x00000000, 0x40D9999A, 0xC0C33333) \
    V(9, 0xC1300000, 0x40D9999A, 0xC0C33333) \
    V(10, 0x00000000, 0x41000000, 0xBFE66666) \
    V(11, 0xC1300000, 0x41000000, 0xBFE66666) \
    V(12, 0x00000000, 0x41000000, 0xBFE66666) \
    V(13, 0xC1300000, 0x41000000, 0xBFE66666) \
    V(14, 0x00000000, 0x40466666, 0x40A66666) \
    V(15, 0xC1300000, 0x40466666, 0x40A66666) \
    V(16, 0x00000000, 0x40466666, 0x40A66666) \
    V(17, 0xC1300000, 0x40466666, 0x40A66666) \
    V(18, 0x00000000, 0xC0466666, 0x40A66666) \
    V(19, 0xC1300000, 0xC0466666, 0x40A66666) \
    V(20, 0x00000000, 0xC0466666, 0x40A66666) \
    V(21, 0xC1300000, 0xC0466666, 0x40A66666) \
    V(22, 0x00000000, 0xC1000000, 0xBFE66666) \
    V(23, 0xC1300000, 0xC1000000, 0xBFE66666)

/* Texture coordinates of a strip, four corners at a time; base scrolls the texture. */
static __inline__ void set_uvs(s32 count, f32 base) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (i % 4 == 0) {
            quad_corners.uv[i].u = base + 0.0f;
            quad_corners.uv[i].v = base + 0.0f;
        }
        if (i % 4 == 1) {
            quad_corners.uv[i].u = base + 1.0f;
            quad_corners.uv[i].v = base + 0.0f;
        }
        if (i % 4 == 2) {
            quad_corners.uv[i].u = base + 0.0f;
            quad_corners.uv[i].v = base + 3.0f;
        }
        if (i % 4 == 3) {
            quad_corners.uv[i].u = base + 1.0f;
            quad_corners.uv[i].v = base + 3.0f;
        }
    }
}

/* the sine and the cosine of an angle */
static __inline__ vu0_q lanes_of(f32 angle) {
    s32 vf15;

    return vu0_c60_apart(angle, vf15);
}

/* The quaternion of a turn about the z axis. */
static __inline__ void quat_to(vu0_q *quat, f32 angle) {
    vu0_q xy = vu0_xy_const(0, 0);
    vu0_q axis = pcpyld_asm(vu0_z_const(0x3F800000), xy);
    vu0_q lanes;

    vu0_normalize_by(&axis, vu0_ones_here());
    lanes = lanes_of(angle * 0.5f);
    *quat = vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear_here(), lanes);
}

/* v turned back about the z axis */
static __inline__ vu0_q turned(vu0_q v, f32 angle) {
    vu0_q quat;

    quat_to(&quat, angle);
    return vu0_spin_back(v, vu0_scale_root2(quat));
}

/* v in the game's units: the corners are given in tenths */
static __inline__ vu0_q tenth_of(vu0_q v) {
    return vu0_scale_xyz(v, vu0_const_x(0x3DCCCCCD));
}

/* v times a scale */
static __inline__ vu0_q scale_by(f32 scale, vu0_q v) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

/* v through a bone's matrix */
static __inline__ void place(vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *v = r[0];
}

/* the smaller of two numbers */
static __inline__ s32 lesser(s32 a, s32 b) {
    return b < a ? b : a;
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its upper half waits
 * in a 4-byte stack slot), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void owner_jet_strips_draw(Moby *moby) __attribute__((register_precision(s4, 128)));

/*
 * Draws four textured strips on the owner's bones (two short ones and two rings). Every second corner is drawn out by a random factor
 * and fades to black. ({ }) around a corner's new value: its address is taken before the value, as on the disc.
 */
void owner_jet_strips_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m0[4];
    vu0_q m1[4];
    f32 scroll;
    s32 i;

    if (vars->owner->visible == 0 || vars->owner->alpha == 0) {
        return;
    }
    scroll = -(f32)(game_frame_count % 10) / 20.0f;
    moby_joint_world_matrix(vars->owner, 0xE, m0);
    moby_joint_world_matrix(vars->owner, 0xF, m1);

    {
        VERTS_0
        set_uvs(12, scroll);
        for (i = 0; i < 12; i++) {
            if (!(i & 1)) {
                quad_corners.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                quad_corners.pos[i] = ({ f32 scale = (fmax_asm(vars->turn_bias / 0.04f, 0.0f) + vars->length_boost / 0.4f) * 0.5f + rand_range(1.5f, 2.5f);
                    scale_by(scale, quad_corners.pos[i]);
                });
                quad_corners.col[i] = lesser(rand_int(0x60, 0x30), vars->owner->alpha) << 24;
            }
            quad_corners.pos[i] = tenth_of(quad_corners.pos[i]);
            quad_corners.pos[i] = ({ turned(quad_corners.pos[i], -1.5707964f); });
            place(&quad_corners.pos[i], m0);
            quad_corners.pos[i] = vu0_add(quad_corners.pos[i], m0[3]);
            quad_corners.pos[i] = vu0_add(quad_corners.pos[i], *owner_jet_strips_offset_ptr);
        }
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture(&quad_corners, 0xD);
        draw_buffers_submit(&quad_corners, 12, 1, 1);
    }

    {
        VERTS_1
        set_uvs(12, scroll);
        for (i = 0; i < 12; i++) {
            if (!(i & 1)) {
                quad_corners.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
            } else {
                quad_corners.pos[i] = ({ f32 scale = fmax_asm(-vars->turn_bias / 0.04f, 0.0f) + vars->length_boost / 0.4f + rand_range(1.5f, 2.5f);
                    scale_by(scale, quad_corners.pos[i]);
                });
                quad_corners.col[i] = lesser(rand_int(0x60, 0x30), vars->owner->alpha) << 24;
            }
            quad_corners.pos[i] = tenth_of(quad_corners.pos[i]);
            quad_corners.pos[i] = ({ turned(quad_corners.pos[i], -1.5707964f); });
            place(&quad_corners.pos[i], m1);
            quad_corners.pos[i] = vu0_add(quad_corners.pos[i], m1[3]);
            quad_corners.pos[i] = vu0_add(quad_corners.pos[i], *owner_jet_strips_offset_ptr);
        }
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture(&quad_corners, 0xD);
        draw_buffers_submit(&quad_corners, 12, 1, 1);
    }

    {
        vu0_q m2[4];

        moby_joint_world_matrix(vars->owner, 0xC, m2);
        {
            VERTS_2
            set_uvs(24, scroll);
            for (i = 0; i < 24; i++) {
                if (!(i & 1)) {
                    quad_corners.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
                } else {
                    quad_corners.pos[i] = ({
                        f32 scale = vars->length_boost / 0.4f + rand_range(1.5f, 2.5f);
                        scale_by(scale, quad_corners.pos[i]);
                    });
                    quad_corners.col[i] = lesser(rand_int(0x60, 0x30), vars->owner->alpha) << 24;
                }
                quad_corners.pos[i] = tenth_of(quad_corners.pos[i]);
                quad_corners.pos[i] = ({ turned(quad_corners.pos[i], -1.5707964f); });
                place(&quad_corners.pos[i], m2);
                quad_corners.pos[i] = vu0_add(quad_corners.pos[i], m2[3]);
                quad_corners.pos[i] = vu0_add(quad_corners.pos[i], *owner_jet_strips_offset_ptr);
            }
            gs_set_blend_mode(&quad_corners, 1, 1, 1);
            gs_set_texture(&quad_corners, 0xD);
            draw_buffers_submit(&quad_corners, 24, 1, 1);
            gs_set_texture(&quad_corners, 0x2C);
            draw_buffers_submit(&quad_corners, 24, 1, 1);
        }

        {
            VERTS_3
            set_uvs(24, scroll);
            for (i = 0; i < 24; i++) {
                if (!(i & 1)) {
                    quad_corners.col[i] = ((s32)((vars->owner->alpha >> 7) * 255.0f) << 24) | 0x204060;
                } else {
                    quad_corners.pos[i] = ({
                        f32 scale = vars->length_boost / 0.4f * rand_range(1.5f, 2.5f);
                        scale_by(scale, quad_corners.pos[i]);
                    });
                    quad_corners.col[i] = lesser(rand_int(0x60, 0x30), vars->owner->alpha) << 24;
                }
                quad_corners.pos[i] = tenth_of(quad_corners.pos[i]);
                quad_corners.pos[i] = ({ turned(quad_corners.pos[i], -1.5707964f); });
                place(&quad_corners.pos[i], m2);
                quad_corners.pos[i] = vu0_add(quad_corners.pos[i], m2[3]);
                quad_corners.pos[i] = vu0_add(quad_corners.pos[i], *owner_jet_strips_offset_ptr);
            }
            gs_set_blend_mode(&quad_corners, 1, 1, 1);
            gs_set_texture(&quad_corners, 0xD);
            draw_buffers_submit(&quad_corners, 24, 1, 1);
            gs_set_texture(&quad_corners, 0x2C);
            draw_buffers_submit(&quad_corners, 24, 1, 1);
        }
    }
}
