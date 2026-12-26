/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q rows[4];
    vu0_q inverse[4];
} Cuboid;

typedef struct {
    u8 pad0[0x12];
    s16 f12;
    u8 pad14[0x20 - 0x14];
    s32 *cuboid_indices;
    u8 pad24[0x30 - 0x24];
} Path;

typedef struct {
    u8 pad0[0x20];
    Path paths[1];
} Paths;

typedef struct {
    u8 pad0[0x54];
    s32 area_index;
    u8 pad58[0x64 - 0x58];
    f32 level;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

Moby *weather_controller_moby = 0;
s32 weather_visible_opening_count = 0;
u8 weather_openings_front_visible = 0;
extern vu0_q D_003A0C10[4];
extern vu0_q str_fff_2[4];
vu0_q *weather_opening_quad_corners = D_003A0C10;
vu0_q *weather_opening_large_quad_corners = str_fff_2;
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    f32 (*uv)[2];
} quad_colors;
extern Paths *level_areas;
extern Cuboid *level_cuboids;
extern s32 weather_opening_indices[];
extern u8 weather_opening_sides[];
extern u8 strip_texcoord_sets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Draws a quad at every marked place of the current path, with a larger shape for mode 1 once the value of the path has reached 1. */
void weather_openings_draw(s32 mode) {
    vu0_q *corners;
    Path *path;
    Vars *vars;
    s32 i;
    s32 k;

    if (weather_controller_moby != 0) {
        vars = weather_controller_moby->pvars;
        if (weather_openings_front_visible != 0) {
            gs_set_blend_mode(&quad_corners, 0xC, 1, 1);
            gs_set_texture(&quad_corners, 0x16);
            quad_colors.colors[0] = 0x80808080;
            quad_colors.colors[1] = 0x80808080;
            quad_colors.colors[2] = 0x80808080;
            quad_colors.colors[3] = 0x80808080;
            copy_aligned(quad_colors.uv, entry(strip_texcoord_sets, 3), 0x20);
            path = &level_areas->paths[vars->area_index];
            if (mode != 1 || vars->level < 1.0f) {
                corners = weather_opening_quad_corners;
            } else {
                corners = weather_opening_large_quad_corners;
            }
            for (i = 0; i < weather_visible_opening_count; i++) {
                if (weather_opening_sides[i] != 0) {
                    Cuboid *cuboid = &level_cuboids[path->cuboid_indices[weather_opening_indices[i]]];
                    for (k = 0; k < 4; k++) {
                        quad_corners[k] = vu0_turn_point(corners[k], cuboid->rows, cuboid->rows[3]);
                    }
                    draw_buffers_submit_quad(&quad_corners, 1);
                }
            }
        }
    }
}
