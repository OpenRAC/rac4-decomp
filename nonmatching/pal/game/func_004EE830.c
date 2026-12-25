/* cflags: @divpad -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 47/588 (20 words differ).
 * Check: python3 tools/check_func.py --version pal func_004EE830 nonmatching/pal/game/func_004EE830.c --diff */
#include "vu0.h"

typedef struct {
    vu0_q f00;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x9B];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
} Moby;

typedef struct {
    s32 f0;
    f32 f4;
    u8 pad8[8];
} Entry;

extern vu0_q D_00229CC0;
extern vu0_q D_00229CE0;
typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 padA[0xAE];
    s32 fB8[4];
} Table;

extern Table D_00327A60;
extern Entry D_003DB5A8[];

extern void func_00470FD0(Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ vu0_q my_quat(vu0_q axis, f32 half) {
    s32 vf15; vu0_q clear = vu0_clear(), lanes = vu0_call_c60(half, vf15);
    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), clear, lanes);
}
/* Cross product, up x side. */
static __inline__ vu0_q cross(vu0_q up, vu0_q side) {
    return vu0_cross_xyz(side, up, side);
}

/* The second row of a basis turned around an axis. */
static __inline__ vu0_q turned(vu0_q in, vu0_q axis, f32 angle) {
    return vu0_spin_back(in, vu0_scale(my_quat(axis, angle * 0.5f), vu0_root2_x()));
}
static __inline__ void set_first(vu0_q *basis) {
    basis[0] = unit_of(cross(basis[1], basis[2]));
}
static __inline__ void spin_two(vu0_q *basis, vu0_q axis, f32 angle) {
    basis[1] = turned(basis[1], axis, angle);
    basis[2] = unit_of(vu0_cross_xyz(basis[1], axis, basis[1]));
}
static __inline__ Entry *entry_at(Entry *table, s32 index) {
    return &table[index];
}

static __inline__ s32 is_large(Moby *moby) {
    return moby->fBC == 0x24F2;
}

/* Turns an object a little around the vertical and moves it with an offset. */
void func_004EE830(Moby *moby, vu0_q offset) {
    vu0_q up, move, axis, row;
    vu0_q *basis;
    Entry *entry;
    s32 index;
    u64 none;

    if (moby == 0 || moby->f20 == 0xFE || moby->f20 == 0xFD) {
        return;
    }
    if (is_large(moby)) {
        up = vu0_scale_xyz(D_00229CE0, vu0_const_x(0x40200000));
    } else {
        up = vu0_scale_xyz(D_00229CE0, vu0_const_x(0x40400000));
    }
    none = vu0_pair_const(0, 0);
    move = vu0_pack(none, none);
    move = vu0_add_xyz(move, vu0_add_xyz(D_00229CC0, up));
    move = vu0_add_xyz(move, offset);
    entry = D_003DB5A8;
    entry += D_00327A60.f8;
    move = vu0_add_xyz(move, vu0_scale_xyz(moby->fC0[0], vu0_load_x(entry->f4)));
    axis = vu0_pack(none, vu0_pair_const(0x3F800000, 0));
    spin_two(moby->fC0, axis, 0.027925268f); set_first(moby->fC0);
    move = vu0_sub_xyz(move, vu0_scale_xyz(vu0_scale_xyz(moby->f00, vu0_const_x(0x3F800000)), vu0_const_x(0x3A800000)));
    moby->f10 = vu0_add_xyz(moby->f10, move);
    func_00470FD0(moby);
}
