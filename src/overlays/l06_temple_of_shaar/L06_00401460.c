/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    f32 height;
    f32 open;
    u8 pad08[8];
    s32 other;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x50];
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q *D_00222410;
extern struct {
    s32 *colors;
    Uv *uv;
} D_00222414;
extern Moby *D_00222614;
extern s32 game_frame_count[1];
extern Uv D_003A5320[];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* The four picture corners of the table from `first` on into the quad. */
static __inline__ void load(const Uv *table, s32 first) {
    copy_aligned(D_00222414.uv, table + first, 0x20);
}

/* The same corners moved by (du, dv). */
static __inline__ void scroll(const Uv *table, s32 first, f32 du, f32 dv) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222414.uv[i].u = table[first + i].u + du;
        D_00222414.uv[i].v = table[first + i].v + dv;
    }
}

/* Draws the quad between this object and its partner, its two pictures scrolling sideways in opposite directions
 * every three seconds. */
void func_L06_00401460(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *other = &D_00222614[vars->other];
    Vars *theirs = other->vars;
    vu0_q up;
    f32 shift;
    s32 period;
    vu0_q corner;

    up = vu0_join(vu0_pair_const(0, 0), vu0_pair_mixed((fmax_asm(vars->open, theirs->open) - 1.0f) * -11.0f, 0.0f));
    gs_set_texture(&D_00222410, 0x20);
    gs_set_blend_mode(&D_00222410, 1, 1, 1);
    D_00222414.colors[0] = 0xB8051215;
    D_00222414.colors[1] = 0xB8051215;
    D_00222414.colors[2] = 0xB8051215;
    D_00222414.colors[3] = 0xB8051215;
    load(D_003A5320, 12);
    corner = vu0_set_z(moby->position, vu0_load_x(vars->height));
    D_00222410[0] = corner;
    D_00222410[1] = vu0_add_xyz(corner, up);
    corner = vu0_set_z(other->position, vu0_load_x(theirs->height));
    D_00222410[2] = corner;
    D_00222410[3] = vu0_add_xyz(corner, up);
    period = 180;
    shift = (f32)(game_frame_count[0] % period) / (f32)period;
    scroll(D_003A5320, 12, shift, 0.0f);
    draw_buffers_submit_quad(&D_00222410, 1);
    scroll(D_003A5320, 16, -shift, 0.0f);
    draw_buffers_submit_quad(&D_00222410, 1);
}
