/* cflags: @divpad -G16 -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct CheckpointGlowVars {
    s32 f0;
    f32 fade;
} CheckpointGlowVars;

typedef struct Moby {
    char pad0[0x10];
    vu0_q position;
    u8 state;
    char pad21[0xAC - 0x21];
    CheckpointGlowVars *vars;
} Moby;

typedef struct Camera {
    vu0_q f0;
    char pad10[0x460];
} Camera;

extern struct {
    vu0_q *points;
    u32 *colors;
    void *texcoords;
} quad_corners;
extern s32 current_view;
extern Camera camera_eye_position[];
extern Camera D_0022CFD0[];
extern const vu0_q checkpoint_glow_quad_offsets[4];
extern const u8 checkpoint_glow_texture_coords[];
extern f32 lerp_float(f32, f32, f32);
extern u32 color_mix(u32, u32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. eye is the line of sight, then the centre. */
static __inline__ void place(const vu0_q *at, f32 size, f32 depth, vu0_q *m) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    eye = vu0_sub_xyz(camera_eye_position[0].f0, *at);
    row = D_0022CFD0[current_view].f0;
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = vu0_resize_at_acc(&side, size, &acc);
    /* FAKEMATCH: an empty barrier, no instruction. global-alloc ranks view (12 / life 56) and the copy inside the resize of
     * side (3 / 14) exactly alike and gives view $vf7; one insn more in view's life puts the copy first, as on the disc. */
    __asm__("" : "=j"(right) : "0"(right));
    high = vu0_resize_at_acc(&up, size, &acc);
    vu0_resize_into(base, eye, depth);
    eye = vu0_add_xyz(base, *at);
    base = eye;
    base = vu0_set_w(base, vu0_w_bits(0x3F800000));
    set_rows(m, view, right, high, base);
}

/* Draws the glow of an object as a square that faces the camera; its color and its size follow the state and the timer. */
void checkpoint_draw_glow(Moby *moby) {
    CheckpointGlowVars *vars = moby->vars;
    u32 color;
    f32 size;
    s32 i;
    vu0_q rows[4];

    if (vars == NULL) {
        return;
    }
    switch (moby->state) {
    case 3:
        color = color_mix(0x804040FF, 0x80101030, vars->fade);
        size = lerp_float(4.0f, 5.0f, (1.0f - vars->fade) * (1.0f - vars->fade));
        break;
    case 4:
        color = 0x80101030;
        size = 4.0f;
        break;
    case 5:
        color = color_mix(0x101030, 0x804040FF, vars->fade * vars->fade);
        size = lerp_float(10.0f, 4.0f, vars->fade);
        break;
    case 6:
        color = color_mix(0x101080, 0x80101080, vars->fade * vars->fade);
        size = lerp_float(10.0f, 4.0f, vars->fade);
        break;
    case 7:
        color = color_mix(0x101080, 0x80101080, vars->fade * vars->fade);
        size = lerp_float(2.0f, 4.0f, vars->fade);
        break;
    default:
        return;
    }
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    gs_set_texture(&quad_corners, 0xB);
    copy_aligned(quad_corners.texcoords, entry(checkpoint_glow_texture_coords, 3), 0x20);
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
    place(&moby->position, size, 0.0f, rows);
    for (i = 0; i < 4; i++) {
        put_at(&quad_corners.points[i], &checkpoint_glow_quad_offsets[i], rows);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
