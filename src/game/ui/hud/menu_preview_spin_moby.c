/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0x9B];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    s32 f0;
    f32 f4;
    u8 pad8[8];
} Entry;

typedef struct {
    u8 pad0[8];
    s16 previewed_item;
    u8 padA[0xAE];
    s32 fB8[4];
} MenuPreview;

extern vu0_q camera_position;
extern vu0_q camera_view_axes;
extern MenuPreview menu_preview;
extern Entry menu_preview_layouts[];

extern void moby_update_bounds(Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* A vector turned around an axis. */
static __inline__ vu0_q turned(vu0_q in, vu0_q axis, f32 angle) {
    vu0_q clear, lanes, quat;
    s32 acc;
    f32 vf15;

    lanes = vu0_c60_fp_acc(angle * 0.5f, vf15, acc);
    clear = vu0_clear();
    quat = vu0_sub_y_w(vu0_axis_xyz(axis, lanes), clear, lanes);
    return vu0_spin_back_on_acc(in, vu0_scale(quat, vu0_root2_x()), acc);
}

/* Turns the second row of a basis around the first and makes the third fit. */
static __inline__ void turn_rows(vu0_q *basis, vu0_q axis, f32 angle) {
    basis[1] = turned(basis[1], axis, angle);
    basis[2] = unit_of(vu0_cross_xyz(basis[1], axis, basis[1]));
}

/* The cross product of side and up. */
static __inline__ vu0_q side_of(vu0_q up, vu0_q side) {
    return vu0_cross_xyz(side, up, side);
}

/* Makes the first row of a basis from the other two. */
static __inline__ void set_first(vu0_q *basis) {
    basis[0] = unit_of(side_of(basis[1], basis[2]));
}

/*
 * The first entry of a table, if there is one.
 * FAKEMATCH: the table is never 0, so the test leaves no code. Its label ends the block in which cse knows that the pointer is a constant; without
 * it cse makes the pointer the second operand of the addu that steps it, and the disc has it first.
 */
static __inline__ Entry *first_of(Entry *table) {
    if (table == 0) {
        return 0;
    }
    return table;
}

static __inline__ s32 is_large(Moby *moby) {
    return moby->class_id == 0x24F2;
}

/* Turns an object a little around the vertical and moves it with an offset. */
void menu_preview_spin_moby(Moby *moby, vu0_q offset) {
    vu0_q up, move, axis;
    Entry *entry;
    u64 none;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    if (is_large(moby)) {
        up = vu0_scale_xyz(camera_view_axes, vu0_const_x(0x40200000));
    } else {
        up = vu0_scale_xyz(camera_view_axes, vu0_const_x(0x40400000));
    }
    none = vu0_pair_const(0, 0);
    move = vu0_pack(none, none);
    move = vu0_add_xyz(move, vu0_add_xyz(camera_position, up));
    move = vu0_add_xyz(move, offset);
    entry = first_of(menu_preview_layouts);
    entry += menu_preview.previewed_item;
    move = vu0_add_xyz(move, vu0_scale_xyz(moby->basis[0], vu0_load_x(entry->f4)));
    axis = vu0_pack(none, vu0_pair_const(0x3F800000, 0));
    turn_rows(moby->basis, axis, 0.027925268f);
    set_first(moby->basis);
    move = vu0_sub_xyz(move, vu0_scale_xyz(vu0_scale_xyz(moby->bounding_sphere, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000)));
    moby->position = vu0_add_xyz(moby->position, move);
    moby_update_bounds(moby);
}
