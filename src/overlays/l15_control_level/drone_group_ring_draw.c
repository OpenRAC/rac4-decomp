/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xE0];
    vu0_q goal;
    struct Moby *anchor;
    u8 padF4[0xF8 - 0xF4];
    s32 group;
    u8 padFC[0x104 - 0xFC];
    f32 heading_offset;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern f32 angle_add(f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 *moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];
extern u8 billboard_texture_coords[];
extern vu0_q camera_eye_position;

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair[1] * length, pair[0] * length), vu0_pair_const(0, 0)));
}

/* Draws one piece of a ribbon that faces the camera. */
static __inline__ void draw_ribbon(const vu0_q *to, const vu0_q *from, f32 width, f32 height) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(camera_eye_position, *from);
    vu0_q along = vu0_sub_xyz(*to, *from);
    vu0_q t, lift, side, near_side, far_side;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    quad_corners[0] = vu0_add_xyz(*from, near_side);
    quad_corners[1] = vu0_add_xyz(*from, far_side);
    quad_corners[2] = vu0_add_xyz(*to, near_side);
    quad_corners[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws the ring round an object as a ribbon of 32 pieces, and a spoke of light from every active member of its group. from,
 * to and tip are read before they are set, as on the disc: only their w is left. */
void drone_group_ring_draw(Moby *moby) {
    Vars *pvars = moby->vars;
    vu0_q to, from, tip, center, position;
    struct {
        vu0_q q;
    } root;
    s32 i;
    s16 *member_id;
    Moby *member;
    f32 radius = 8.5f;
    f32 z;
    Vars *member_pvars;

    position = moby->position;
    z = vec_z(position);
    center = pvars->anchor->position;
    center = vu0_add_xyz(center, vu0_sub_xyz(position, pvars->goal));
    center = vu0_set_z(center, vu0_float_x(z));
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x15);
    quad_colors.colors[0] = 0xFFFF3030;
    quad_colors.colors[1] = 0xFFFF3030;
    quad_colors.colors[2] = 0xFFFF3030;
    quad_colors.colors[3] = 0xFFFF3030;
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    flat_direction(&from, 3.1415927f, radius);
    from = vu0_add_xyz(from, center);
    for (i = 0; i < 32; i++) {
        if (i < 31) {
            flat_direction(&to, (f32)(i + 1) * 6.2831855f * 0.03125f - 3.1415927f, radius);
        } else {
            flat_direction(&to, 3.1415927f, radius);
        }
        to = vu0_add_xyz(to, center);
        draw_ribbon(&to, &from, 0.0666f, 0.0f);
        from = to;
    }
    member_id = moby_group_lists[pvars->group];
    for (;;) {
        if ((pvars->group & 0xFF) == 0xFF) break;
        if (moby_group_max < pvars->group) break;
        if (member_id == 0) break;
        if (member_id[-1] < 0 && member_id != moby_group_lists[pvars->group]) break;
        member = (Moby *)(moby_array + ((*(u16 *)member_id & 0x7FFF) << 8));
        if (member == 0) break;
        if (member->state == 4) {
            member_pvars = member->vars;
            root.q = member->position;
            flat_direction(&tip, angle_add(member->yaw, member_pvars->heading_offset), 12.0f);
            tip = vu0_add_xyz(tip, member->position);
            draw_ribbon(&tip, &root.q, 0.0666f, 0.0f);
        }
        member_id++;
    }
}
