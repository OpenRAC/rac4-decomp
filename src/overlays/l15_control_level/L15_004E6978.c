/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0xE0];
    vu0_q goal;
    struct Moby *anchor;
    u8 padF4[0xF8 - 0xF4];
    s32 group;
    u8 padFC[0x104 - 0xFC];
    f32 f104;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;

extern f32 angle_add(f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *D_00222490;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222494;
extern u8 *D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];
extern u8 D_003AAEA0[];
extern vu0_q D_0022CCC0;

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
    vu0_q eye = vu0_sub_xyz(D_0022CCC0, *from);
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
    D_00222490[0] = vu0_add_xyz(*from, near_side);
    D_00222490[1] = vu0_add_xyz(*from, far_side);
    D_00222490[2] = vu0_add_xyz(*to, near_side);
    D_00222490[3] = vu0_add_xyz(*to, far_side);
    draw_buffers_submit_quad(&D_00222490, 1);
}

/* Draws the ring round an object as a ribbon of 32 pieces, and a spoke of light from every active member of its group. from,
 * to and tip are read before they are set, as on the disc: only their w is left. */
void func_L15_004E6978(Moby *moby) {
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
    gs_set_blend_mode(&D_00222490, 1, 1, 1);
    gs_set_texture(&D_00222490, 0x15);
    D_00222494.colors[0] = 0xFFFF3030;
    D_00222494.colors[1] = 0xFFFF3030;
    D_00222494.colors[2] = 0xFFFF3030;
    D_00222494.colors[3] = 0xFFFF3030;
    copy_aligned(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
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
    member_id = D_00288B20[pvars->group];
    for (;;) {
        if ((pvars->group & 0xFF) == 0xFF) break;
        if (D_002226E0 < pvars->group) break;
        if (member_id == 0) break;
        if (member_id[-1] < 0 && member_id != D_00288B20[pvars->group]) break;
        member = (Moby *)(D_00222694 + ((*(u16 *)member_id & 0x7FFF) << 8));
        if (member == 0) break;
        if (member->state == 4) {
            member_pvars = member->vars;
            root.q = member->position;
            flat_direction(&tip, angle_add(member->fF8, member_pvars->f104), 12.0f);
            tip = vu0_add_xyz(tip, member->position);
            draw_ribbon(&tip, &root.q, 0.0666f, 0.0f);
        }
        member_id++;
    }
}
