/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xD4];
    f32 fF4;
    f32 fF8;
} Piece;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    u8 pad30[0x34];
    Piece *f64;
    u8 pad68[8];
    vu0_q f70;
} Item;

typedef struct {
    u8 pad0[0x1F0];
    s32 f1F0;
} Row;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 f31;
    u8 pad32[2];
    u8 f34;
    u8 pad35[0x77];
    void *fAC;
} Object;

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
    u8 padBE[0x100 - 0xBE];
} Entry;

extern Entry *moby_list;
extern f32 (**class_vtable_get(s16, s32, s32))(void *);
extern f32 math_atan2(f32, f32);
extern void func_L08_004D0BC8(Object *o);
extern void func_L08_004D0D58(Object *o);
extern void func_L08_004D0E00(Object *o);
extern void func_L08_004D1258(Object *o, s32 group);
extern void func_L08_004CFFC0(Piece *piece);

/* Returns the horizontal distance between two points. */
static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q other = *b;
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, other))), saved));
}

/* Returns the pitch angle of the line from a to b. */
static __inline__ f32 tilt(const vu0_q *a, const vu0_q *b) {
    f32 length = distance_xy(a, b);

    return -math_atan2(length, vu0_lane_z(*b) - vu0_lane_z(*a));
}

/* Returns group i in the pvars. */
static __inline__ Row *row_at(u8 *vars, s32 i) {
    return (Row *)(vars + i * 0x1E0);
}

/* Returns item j of group i in the pvars. */
static __inline__ Item *item_at(u8 *vars, s32 i, s32 j) {
    return (Item *)(vars + (j * 0x50 + i * 0x1E0));
}

/* Updates the chained pieces of the object, turning each toward the next, and drops further groups while the
 * driving value it asks for is far enough along. */
void func_L08_004D0FA8(Object *o) {
    u8 *vars = o->fAC;
    s32 i;
    s32 j;

    if (o->f31 != 0) {
        func_L08_004D0BC8(o);
        func_L08_004D0D58(o);
        func_L08_004D0E00(o);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ((Row *)(vars + i * 0x1E0))->f1F0 - 1; j++) {
                Item *item = (Item *)(vars + i * 0x1E0 + j * 0x50);

                if ((o->f34 ^ 1) & 1) {
                    item->f64->f10 = item->f20;
                    item->f64->fF8 = math_atan2(vec_x(item->f70) - vec_x(item->f20), vec_y(item->f70) - vec_y(item->f20));
                    item->f64->fF4 = tilt(&item->f20, &item->f70);
                }
            }
        }
    }
    if (o->state < 2) {
        Entry *entry = moby_list + *(s32 *)vars;
        f32 (**hook)(void *) = class_vtable_get(entry->fBC, 0x14, 8);
        s32 done = 0;

        if (hook != NULL) {
            while (!done && *(s32 *)(vars + 0x18) < 3) {
                f32 value = (*hook)(entry);

                if (value >= 1.0f) {
                    value = 2.0f;
                }
                if ((*(s32 *)(vars + 0x18) + 1) * 0.33333334f < value) {
                    s32 n;

                    func_L08_004D1258(o, *(s32 *)(vars + 0x18));
                    n = *(s32 *)(vars + 0x18);
                    func_L08_004CFFC0(item_at(vars, n, row_at(vars, n)->f1F0 - 2)->f64);
                    *(s32 *)(vars + 0x18) += 1;
                } else {
                    done = 1;
                }
            }
        }
    }
}
