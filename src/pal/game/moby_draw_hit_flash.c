/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

extern s32 D_00221388[];
extern u8 *moby_get_motion_vars_pal(Moby *);
extern u8 *moby_get_reaction_vars(Moby *);
extern u8 *moby_get_damage_vars_pal(Moby *);
extern void draw_screen_warp_disc(void *, vu0_q *, s32, u32, u32, u32, u32, s32, f32, f32, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    *p = v;
    vu0_normalize(p);
    return r;
}

/* A matrix that stands along front at a place, its second row square to the rotated axis. */
static __inline__ void stand_at(vu0_q *m, vu0_q front, vu0_q place) {
    vu0_q side;

    front = unit_of(front);
    side = unit_of(vu0_cross_xyz(front, vu0_rotated_axis(), front));
    m[3] = place;
    m[0] = front;
    m[1] = side;
    m[2] = vu0_cross_xyz(side, front, side);
}

void moby_draw_hit_flash(Moby *moby) {
    vu0_q m[4];
    vu0_q up[1];
    u8 *ground = moby_get_motion_vars_pal(moby);
    u8 *body = moby_get_reaction_vars(moby);
    u8 *height = moby_get_damage_vars_pal(moby);

    if (body && ground && height) {
        vu0_q place, scale, step, away, tall;
        vu0_q *rows;
        f32 part, size;

        part = (f32)*(u16 *)(body + 0x68) / 5.0f;
        size = (1.0f - part) * 3.0f;
        away = vu0_sub_xyz(moby->position, vu0_sub_xyz(moby->position, *(vu0_q *)(ground + 0x120)));
        place = moby->position;
        tall = vu0_load_x(*(s32 *)(height + 0x14));
        up[0] = vu0_rotated_axis(); /* the disc stores it at 0x50(sp) too and never reads it */
        step = vu0_scale_xyz(*(vu0_q *)(ground + 0x120), vu0_const_x(0x41200000));
        place = vu0_add_z(place, tall);
        place = vu0_sub_xyz(place, step);
        stand_at(m, away, place);
        scale = vu0_float_x(size);
        m[0] = vu0_scale_xyz(m[0], scale);
        m[1] = vu0_scale_xyz(m[1], scale);
        m[2] = vu0_scale_xyz(m[2], scale);
        rows = m;
        draw_screen_warp_disc(D_00221388, rows, 8, 0x7F808080, 0x7F808080, 0x80808080, 0x80808080, 0x4D, part, 0.0f, -1);
    }
}
