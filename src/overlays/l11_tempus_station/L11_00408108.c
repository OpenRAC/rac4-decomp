/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x34];
    s32 life;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q *D_00222510;
extern u32 *D_00222514;
extern void *D_00222518;
extern vu0_q D_0022CCA0[];
extern vu0_q D_003A4D30[4];
extern u8 D_003A4D70[][0x20];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 timer_tick(s32 *);

/* The sizes of the two sheets, a quadword each. */
static __inline__ vu0_q large_size(void) {
    return vu0_const_x(0x41A00000); /* 20.0f */
}

/* Side scale of the smaller sheet, 10. */
static __inline__ vu0_q small_size(void) {
    return vu0_const_x(0x41200000); /* 10.0f */
}

/* Places a frame of the camera's axes at a point, moved towards the camera, with the two side axes scaled. */
static __inline__ void place_frame(vu0_q *m, const vu0_q *pos, f32 near, vu0_q size) {
    vu0_q front = D_0022CCA0[0], side = D_0022CCA0[1], up = D_0022CCA0[2];
    vu0_q place;

    side = vu0_scale_xyz(side, size);
    up = vu0_scale_xyz(up, size);
    place = vu0_resize_own(front, near);
    place = vu0_add_xyz(place, *pos);
    place = vu0_set_w(place, vu0_w_bits(0x3F800000));
    m[0] = front;
    m[1] = side;
    m[2] = up;
    m[3] = place;
}

/* Loads one of the sets of texture coordinates. */
static __inline__ void coords(void *out, s32 kind) {
    copy_aligned(out, D_003A4D70[kind], 0x20);
}

/* Turns one corner into the frame. */
static __inline__ void put(vu0_q *out, vu0_q corner, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(corner, m);
    *out = point[0];
}

/* Draws the two sheets of a glow in front of an object, which fades as its time runs out. */
void func_L11_00408108(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    u32 color;
    s32 i;

    if (vars->life == 0) {
        return;
    }
    gs_set_texture(&D_00222510, 0x2C);
    gs_set_blend_mode(&D_00222510, 1, 1, 1);
    coords(D_00222518, 3);
    color = ((s32)(fmin_asm(1.0f, vars->life / 24.0f) * 255.0f) << 24) | 0x7F5050;
    D_00222514[0] = color;
    D_00222514[1] = color;
    D_00222514[2] = color;
    D_00222514[3] = color;
    place_frame(m, &moby->pos, -1.0f, large_size());
    for (i = 0; i < 4; i++) {
        put(&D_00222510[i], D_003A4D30[i], m);
    }
    draw_buffers_submit_quad(&D_00222510, 1);
    place_frame(m, &moby->pos, -1.2f, small_size());
    for (i = 0; i < 4; i++) {
        put(&D_00222510[i], D_003A4D30[i], m);
    }
    draw_buffers_submit_quad(&D_00222510, 1);
    timer_tick(&vars->life);
}
