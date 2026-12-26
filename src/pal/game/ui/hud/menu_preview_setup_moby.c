/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xC];
    u8 count;
} Sequences;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Sequences *sequences;
    u8 pad28[8];
    u8 alpha;
    u8 mode;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x4C];
    vu0_q basis[3];
    vu0_q rotation;
} Moby;

typedef struct {
    u8 pad0[8];
    s16 slot;
    u8 padA[0xAE];
    Moby *moby;
} Menu;

typedef struct {
    f32 scale;
    u8 pad4[0xC];
} Size;

extern Menu menu_preview;
extern Size menu_preview_layouts[];
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void moby_update_bounds(Moby *);
extern void moby_set_anim_frame_pal(Moby *, s32, f32);
extern void menu_preview_reset_moby(Moby *, s32);

/* Copies a vector. */
static __inline__ void copy(vu0_q *dst, vu0_q src) {
    *dst = src;
}

/* A vector from its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    vu0_cross_onto(&b, a);
    return b;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* Makes the first row of a basis from the other two. */
static __inline__ void set_first(vu0_q *m) {
    m[0] = unit(cross(m[2], m[1]));
}

/* Sets up a moby shown in a menu: its class, scale, place and rotation, and the animation it
   plays. A null moby means the menu's first one; returns the moby. */
Moby *menu_preview_setup_moby(s32 class_id, s32 sequence, Moby *moby) {
    vu0_q none, one, x_axis, y_axis, z_axis;
    vu0_q lanes, tilt_lanes, clear, spin, tilt;
    vu0_q a, b, turn;
    vu0_q *m;
    Size *layout;
    f32 vf15;

    if (moby == 0) {
        moby = menu_preview.moby;
    }
    m = moby->basis;
    menu_preview_reset_moby(moby, class_id);
    moby->flags &= ~0x43;
    layout = &menu_preview_layouts[menu_preview.slot];
    moby->alpha = 0xFF;
    moby->f32 = 0x20;
    moby->mode = 1;
    moby->scale *= layout->scale;
    moby->flags |= 0x100;
    moby->position = join(vu0_pair_const_q(0x40A00000, 0x40A00000), vu0_pair_const_q(0x44610000, 0x3F800000));
    moby->rotation = 0;
    none = vu0_pair_const_q(0, 0);
    one = vu0_pair_const_q(0x3F800000, 0);
    x_axis = vu0_join(one, none);
    y_axis = vu0_join(vu0_pair_const_q(0, 0x3F800000), none);
    z_axis = vu0_join(none, one);
    m[0] = z_axis;
    lanes = vu0_c60_apart_in_fp(-1.00356436f, vf15);
    tilt_lanes = vu0_c60_apart_fp(-0.174532920f, vf15);
    clear = vu0_clear();
    spin = vu0_sub_y_w(vu0_axis_xyz(z_axis, lanes), clear, lanes);
    tilt = vu0_sub_y_w(vu0_axis_xyz(y_axis, tilt_lanes), clear, tilt_lanes);
    copy(&a, tilt);
    copy(&b, spin);
    /* FAKEMATCH: no instruction. It reads vf15 once more, so vf15 does not end at the second call: sched1 then counts that call as
     * two registers born (lanes and vf15) and puts the constant pairs of the same priority in front of it, as on the disc. The other
     * operands only place it: turn (a barrier on that variable alone) behind the last store, sequence as a register that lives on, so it
     * goes behind the three arguments, and m so that m keeps its saved register in front of sequence. */
    __asm__("" : "+m"(turn), "+r"(sequence), "+f"(vf15) : "r"(m));
    quat_multiply(&turn, &a, &b);
    m[1] = vu0_spin_back(x_axis, vu0_scale(turn, vu0_root2_x()));
    m[2] = unit(cross(z_axis, m[1]));
    set_first(moby->basis);
    if (sequence >= 0) {
        moby_set_anim_frame_pal(moby, sequence, 0.0f);
    } else if (moby->sequences != 0 && moby->sequences->count >= 2) {
        moby_set_anim_frame_pal(moby, 1, 0.0f);
    }
    if (!(moby->flags & 4)) {
        moby_update_bounds(moby);
    }
    return moby;
}
