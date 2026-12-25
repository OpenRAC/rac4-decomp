/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0x50];
} Moby;

typedef struct {
    u8 pad00[0xD0];
    vu0_q side;
    vu0_q up;
} View;

typedef struct Vars {
    s32 from;
    s32 to;
    View *view;
    f32 alpha;
} Vars;

extern vu0_q *D_L00_00222350;
extern struct {
    s32 *colors;
    f32 (*uv)[2];
} D_L00_00222354;
extern Moby *D_002214F4;
extern s32 game_frame_count;
extern u8 D_004B1210[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_0044E158(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Sets the four texture coordinates to those of a table entry, moved. */
static __inline__ void move_uv(f32 (*from)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_L00_00222354.uv[i][0] = from[i][0] + u;
        D_L00_00222354.uv[i][1] = from[i][1] + v;
    }
}

/* Draws a band between two mobys twice, its picture running one way and the other. */
void func_L01_00447448(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *from = &D_002214F4[vars->from];
    Moby *to = &D_002214F4[vars->to];
    vu0_q xy, zw;
    vu0_q up, side, offset, middle;
    s32 color;
    f32 scroll;
    s32 period;

    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    func_0044DBE0(&D_L00_00222350, 0xD);
    color = ((s32)(vars->alpha * 200.0f) << 24) | 0xFF4010;
    D_L00_00222354.colors[0] = color;
    D_L00_00222354.colors[1] = color;
    D_L00_00222354.colors[2] = color;
    D_L00_00222354.colors[3] = color;
    copy_aligned(D_L00_00222354.uv, entry(D_004B1210, 3), 0x20);
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3E4CCCCD, 0);
    offset = vu0_join(xy, zw);
    up = vu0_resize_at_slot(&vars->view->up, 1.35f);
    side = vu0_resize_at_slot(&vars->view->side, 5.0f);
    middle = vu0_add_xyz(vu0_add_xyz(from->position, up), offset);
    D_L00_00222350[0] = vu0_add_xyz(middle, side);
    D_L00_00222350[1] = vu0_sub_xyz(middle, side);
    middle = vu0_add_xyz(vu0_sub_xyz(to->position, up), offset);
    D_L00_00222350[2] = vu0_add_xyz(middle, side);
    D_L00_00222350[3] = vu0_sub_xyz(middle, side);
    period = 150;
    scroll = (f32)(game_frame_count % period) / (f32)period;
    move_uv((f32 (*)[2])entry(D_004B1210, 3), scroll, 0.0f);
    func_0044E158(&D_L00_00222350, 1);
    move_uv((f32 (*)[2])entry(D_004B1210, 4), -scroll, 0.0f);
    func_0044E158(&D_L00_00222350, 1);
}
