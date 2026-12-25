/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* A texture corner. */
typedef struct {
    f32 u, v;
} TexCoord;

/* One of the nine sheets of the beam: its corners, their texture corners, and the bone it hangs on. */
typedef struct {
    vu0_q corners[4];
    TexCoord texcoords[4];
    u8 pad60[8];
    s32 bone;
    u8 left;
    u8 pad6D[3];
} Sheet;

typedef struct {
    vu0_q f0;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    u8 pad00[0x108];
    void *f108;
    void *f10C;
    u8 pad110[0x1BC - 0x110];
    s32 f1BC;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void func_0044D668(void *, u64);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern s32 rand_below(s32);
extern f32 lerp_float(f32, f32, f32);
extern u64 func_L15_00518658(void);
extern s32 current_view;
extern vu0_q *D_00222490;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} D_00222494;
extern View D_0022CD80[];
extern Sheet D_003AA6A0[];
extern u8 D_003AAEA0[];

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_dot_xyz(d, d), saved));
}

/* A row of the table of texture corners. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners one color. */
static __inline__ void set_color(u32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
}

/* One number as a part of another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A vector in memory. */
static __inline__ vu0_q read(const vu0_q *v) {
    return *v;
}

/* Copies a texture corner. */
static __inline__ void copy_uv(TexCoord *to, const TexCoord *from) {
    *to = *from;
}

/* v = the value between low and high at part, held between the two. */
#define LERP_WITHIN(v, low, high, part) { \
    f32 part_ = (part), low_ = (low), high_ = (high); \
    v = func_004756D0(low_, high_, part_); \
    v = high_ < v ? high_ : v; \
    v = v < low_ ? low_ : v; \
}

/* Draws the nine textured sheets of the beam between the boss's two hands, made wider the
   farther the camera is, in one of three styles chosen by pvars+0x1BC. */
void control_boss_beam_draw(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q place;
    vu0_q eye;
    f32 scale;

    eye = D_0022CD80[current_view].f0;
    moby_joint_world_position(D_003AA6A0[4].left ? vars->f108 : vars->f10C, D_003AA6A0[4].bone, &place);
    LERP_WITHIN(scale, 0.025f, 0.25f, ratio(distance(eye, place), 100.0f));
    if (vars->f1BC == 2 || vars->f1BC == 3) {
        func_0044D668(&D_00222490, func_L15_00518658());
        copy_aligned(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&D_00222490, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = D_003AA6A0;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    vu0_q corner;

                    *(points + i) = read(&D_003AA6A0[n].corners[i]);
                    corner = *(points + i);
                    {
                        f32 y = scale;

                        if ((0.0f < vec_y(corner)) == 0) {
                            y = -scale;
                        }
                        corner = vu0_set_y(corner, vu0_float_x(y));
                    }
                    *(points + i) = corner;
                    corner = vu0_turn4(corner, m);
                    *(points + i) = corner;
                    corner = vu0_add_xyz(corner, m[3]);
                    *(points + i) = corner;
                    copy_uv(&D_00222494.texcoords[i], &D_003AA6A0[n].texcoords[i]);
                }
                D_00222490[0] = points[0];
                D_00222490[1] = points[1];
                D_00222490[2] = points[2];
                D_00222490[3] = points[3];
                draw_buffers_submit_quad(&D_00222490, 1);
            }
        }
    } else if (vars->f1BC == 1) {
        gs_set_texture(&D_00222490, 0x1A);
        copy_aligned(D_00222494.texcoords, entry(D_003AAEA0, rand_below(8)), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&D_00222490, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = D_003AA6A0;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    vu0_q corner;

                    *(points + i) = read(&D_003AA6A0[n].corners[i]);
                    corner = *(points + i);
                    {
                        f32 y = scale;

                        if ((0.0f < vec_y(corner)) == 0) {
                            y = -scale;
                        }
                        corner = vu0_set_y(corner, vu0_float_x(y));
                    }
                    *(points + i) = corner;
                    corner = vu0_turn4(corner, m);
                    *(points + i) = corner;
                    corner = vu0_add_xyz(corner, m[3]);
                    *(points + i) = corner;
                }
                D_00222490[0] = points[0];
                D_00222490[1] = points[1];
                D_00222490[2] = points[2];
                D_00222490[3] = points[3];
                draw_buffers_submit_quad(&D_00222490, 1);
            }
        }
    } else if (vars->f1BC == 4) {
        gs_set_texture(&D_00222490, 0x62);
        copy_aligned(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&D_00222490, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = D_003AA6A0;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    f32 y = scale;
                    vu0_q corner;

                    *(points + i) = read(&D_003AA6A0[n].corners[i]);
                    corner = *(points + i);
                    if ((0.0f < vec_y(corner)) == 0) {
                        y = -y;
                    }
                    corner = vu0_set_y(corner, vu0_float_x(y));
                    *(points + i) = corner;
                    corner = vu0_turn4(corner, m);
                    *(points + i) = corner;
                    corner = vu0_add_xyz(corner, m[3]);
                    *(points + i) = corner;
                    copy_uv(&D_00222494.texcoords[i], &D_003AA6A0[n].texcoords[i]);
                }
                D_00222490[0] = points[0];
                D_00222490[1] = points[1];
                D_00222490[2] = points[2];
                D_00222490[3] = points[3];
                draw_buffers_submit_quad(&D_00222490, 1);
            }
        }
    }
}
