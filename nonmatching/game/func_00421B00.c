/* Not matching yet: BYTES 90/452 (tools/try_func.py func_00421B00 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s16 kind;
    u8 pad2[0xE];
    f32 x, y, z, w;
    f32 x2, y2, z2, w2;
} Spot;

typedef struct {
    s32 count;
    u8 pad4[0x2C];
    Spot spots[1];
} SpotList;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Mover;

typedef struct {
    u8 pad0[0x30];
    void *f30;
    u8 pad34[0xA];
    u8 spot;
} Link;

extern void func_00420EF8(vu0_q, Link *);
extern SpotList *func_0046C690(void *);
extern s32 func_00472818(void *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1];
    vu0_q product = vu0_square(v);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a quarter of the way to its spot on the object it is linked to, unless that is a jump of more than 10. */
void func_00421B00(Mover *mover, Link *link) {
    void *object = link->f30;
    SpotList *list;
    Spot *spot;
    vu0_q target, old, scale;
    s32 i;

    if (object == 0 || func_00472818(object)) {
        return;
    }
    if (link->spot >> 7) {
        func_00420EF8(mover->position, link);
    }
    list = func_0046C690(object);
    if (list == 0) {
        return;
    }
    target = vu0_zero();
    spot = list->spots;
    old = mover->position;
    for (i = 0; i < list->count; i++) {
        if (spot->kind == 0) {
            if (i == (s8)link->spot) {
                target = join(vu0_load_pair(spot->x, spot->y), vu0_load_pair(spot->z, spot->w));
            }
            spot = (Spot *)((u8 *)spot + 0x20);
        } else if (spot->kind == 1) {
            if (i == (s8)link->spot) {
                vu0_q from = join(vu0_load_pair(spot->x, spot->y), vu0_load_pair(spot->z, 0));
                vu0_q to = join(vu0_load_pair(spot->x2, spot->y2), vu0_load_pair(spot->z2, 0));

                target = vu0_sub_xyz(to, from);
scale = vu0_const_x(0x3F000000);
 target = vu0_scale_xyz(target, scale);
 target = vu0_add_xyz(target, from);
            }
            spot = (Spot *)((u8 *)spot + 0x30);
        }
    }
scale = vu0_const_x(0x3E800000);
 mover->position = vu0_add_xyz(mover->position, vu0_scale_xyz(vu0_sub_xyz(target, mover->position), scale));
    if (length2(vu0_sub_xyz(old, mover->position)) > 100.0f) {
        mover->position = old;
    }
}
