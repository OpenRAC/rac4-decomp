/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type2;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    Type2 *f40;
    u8 pad44[8];
    u8 f4C;
} Type1;

/* The sum of two vectors in all four lanes, as a vector of its own. */
static __inline__ vu0_q sum_of(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* A vector turned by the three rows of m, with its own w. */
static inline vu0_q turned(vu0_q v, const vu0_q *m) {
    s32 acc;

    return vu0_turn4_row(v, m[0], m[1], m[2], vu0_unit_r(), acc);
}

/* The world position of a point fixed to a body: its place in the body's axes, plus an offset in the same axes, in the axes of second, or in none, by the kind in f4C. */
void link_world_position(vu0_q *out, Type1 *point, vu0_q *position, vu0_q *axes, vu0_q *second) {
    vu0_q offset = turned(point->f30, axes);

    *out = sum_of(*position, offset);
    if (point->f40 != 0) {
        switch (point->f4C & 0x30) {
        case 0x10:
            offset = turned(point->f40->f10, axes);
            *out = sum_of(*out, offset);
            break;
        case 0x20:
            offset = turned(point->f40->f10, second);
            *out = sum_of(*out, offset);
            break;
        default:
            *out = sum_of(*out, point->f40->f10);
            break;
        }
    }
}
