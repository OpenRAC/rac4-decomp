/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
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
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    u8 pad00[0x108];
    void *body_moby;
    void *f10C;
    u8 pad110[0x1BC - 0x110];
    s32 beam_style;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *pvars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void gs_set_tex0_cached(void *, u64);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern s32 rand_below(s32);
extern f32 lerp_float(f32, f32, f32);
extern u64 offscreen_target_get_tex0(void);
extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} quad_colors;
extern View view_cameras[];
extern Sheet control_boss_beam_sheets[];
extern u8 billboard_texture_coords[];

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
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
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
    Vars *vars = moby->pvars;
    vu0_q place;
    vu0_q eye;
    f32 scale;

    eye = view_cameras[current_view].position;
    moby_joint_world_position(control_boss_beam_sheets[4].left ? vars->body_moby : vars->f10C, control_boss_beam_sheets[4].bone, &place);
    LERP_WITHIN(scale, 0.025f, 0.25f, ratio(distance(eye, place), 100.0f));
    if (vars->beam_style == 2 || vars->beam_style == 3) {
        gs_set_tex0_cached(&quad_corners, offscreen_target_get_tex0());
        copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&quad_corners, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = control_boss_beam_sheets;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->body_moby : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    vu0_q corner;

                    *(points + i) = read(&control_boss_beam_sheets[n].corners[i]);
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
                    copy_uv(&quad_colors.texcoords[i], &control_boss_beam_sheets[n].texcoords[i]);
                }
                quad_corners[0] = points[0];
                quad_corners[1] = points[1];
                quad_corners[2] = points[2];
                quad_corners[3] = points[3];
                draw_buffers_submit_quad(&quad_corners, 1);
            }
        }
    } else if (vars->beam_style == 1) {
        gs_set_texture(&quad_corners, 0x1A);
        copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, rand_below(8)), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&quad_corners, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = control_boss_beam_sheets;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->body_moby : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    vu0_q corner;

                    *(points + i) = read(&control_boss_beam_sheets[n].corners[i]);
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
                quad_corners[0] = points[0];
                quad_corners[1] = points[1];
                quad_corners[2] = points[2];
                quad_corners[3] = points[3];
                draw_buffers_submit_quad(&quad_corners, 1);
            }
        }
    } else if (vars->beam_style == 4) {
        gs_set_texture(&quad_corners, 0x62);
        copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
        set_color(0xFF808080);
        gs_set_blend_mode(&quad_corners, 3, 1, 1);
        {
            s32 n;
            Sheet *sheets;

            for (n = 0; n < 9; n++) {
                vu0_q points[4];
                vu0_q m[4];
                s32 i;
                s32 j;

                sheets = control_boss_beam_sheets;
                for (j = 3; j != -1; j--) { /* the constructor of points: four elements, nothing to do */
                }
                moby_joint_world_matrix(sheets[n].left ? vars->body_moby : vars->f10C, sheets[n].bone, m);
                for (i = 0; i < 4; i++) {
                    f32 y = scale;
                    vu0_q corner;

                    *(points + i) = read(&control_boss_beam_sheets[n].corners[i]);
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
                    copy_uv(&quad_colors.texcoords[i], &control_boss_beam_sheets[n].texcoords[i]);
                }
                quad_corners[0] = points[0];
                quad_corners[1] = points[1];
                quad_corners[2] = points[2];
                quad_corners[3] = points[3];
                draw_buffers_submit_quad(&quad_corners, 1);
            }
        }
    }
}
