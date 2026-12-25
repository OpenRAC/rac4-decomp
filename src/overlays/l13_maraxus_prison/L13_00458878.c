/* cflags: -G16 @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Place;

typedef struct {
    s32 place;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Uv;

typedef struct {
    vu0_q *points;
    s32 *colors;
    Uv *uv;
    s32 fC;
} Quad;

extern Place *D_002229A0;
extern Quad D_00222710;
extern s32 game_frame_count;
extern s32 current_level;
extern Uv D_003A6570[];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad(void *, s32);

/* Gives the four corners of the quad one color. */
static __inline__ void set_colors(s32 color) {
    D_00222710.colors[0] = color;
    D_00222710.colors[1] = color;
    D_00222710.colors[2] = color;
    D_00222710.colors[3] = color;
}

/* Moves four corners of a texture by an offset. */
static __inline__ void scroll(const Uv *table, s32 first, f32 du, f32 dv) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222710.uv[i].u = table[first + i].u + du;
        D_00222710.uv[i].v = table[first + i].v + dv;
    }
}

/* Draws a place's quad twice, its two pictures scrolling sideways in opposite directions every three seconds. */
void func_L13_00458878(Moby *moby) {
    Vars *vars = moby->vars;
    Place *place = &D_002229A0[vars->place];
    vu0_q m[4];
    f32 shift;
    s32 period;

    m[0] = place->rows[0];
    m[1] = place->rows[1];
    m[2] = place->rows[2];
    vu0_store_unit(&m[3]);
    gs_set_blend_mode(&D_00222710, 1, 1, 1);
    gs_set_texture(&D_00222710, 0xD);
    if (current_level == 0xD || current_level == 0x21 || current_level == 0x35 || current_level == 0x49) {
        set_colors(0xB0151515);
    } else {
        set_colors(0x90151515);
    }
    {
        vu0_q up = m[2];
        vu0_q centre = vu0_add_xyz(place->rows[3], up);
        vu0_q side = m[1];

        D_00222710.points[0] = vu0_add_xyz(centre, side);
        D_00222710.points[1] = vu0_sub_xyz(centre, side);
        centre = vu0_sub_xyz(place->rows[3], up);
        D_00222710.points[2] = vu0_add_xyz(centre, side);
        D_00222710.points[3] = vu0_sub_xyz(centre, side);
    }
    period = 180;
    shift = (f32)(game_frame_count % period) / period;
    scroll(D_003A6570, 12, shift, 0.0f);
    draw_buffers_submit_quad(&D_00222710, 1);
    scroll(D_003A6570, 16, -shift, 0.0f);
    draw_buffers_submit_quad(&D_00222710, 1);
}
