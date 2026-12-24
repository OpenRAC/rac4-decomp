/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct { f32 strength; s32 pad; s32 source; } Entry;
typedef struct { vu0_q pos; u8 pad10[0x10]; Entry e20; u8 pad2C[4]; Entry e30; u8 pad3C[4]; Entry e40; } Target;
typedef struct { u8 pad[0x2EFC]; Target *target; } Player;
extern s32 *D_0021DDA4;
extern Player *func_00510BE8(s32);

/* Gives every local player within range a shake from the given point, weaker towards the edge. */
void func_0043D940(s32 source, vu0_q pos, s32 type, f32 strength, f32 inner, f32 outer) {
    s32 i;
    for (i = 0; i < *D_0021DDA4; i++) {
        Target *t = func_00510BE8(i)->target;
        if (t != 0) {
            f32 outerSq = outer * outer;
            f32 s = strength;
            vu0_q d[1];
            f32 distSq;
            d[0] = vu0_reduce_xyz(vu0_square(vu0_sub_xyz(t->pos, pos)), vu0_ones());
            distSq = vu0_read_x(d[0]);
            if (!(outerSq < distSq)) {
                f32 innerSq = inner * inner;
                Entry *e;
                if (innerSq < distSq) {
                    s *= (outerSq - distSq) / (outerSq - innerSq);
                }
                switch (type) {
                case 0: e = &t->e20; break;
                case 1: e = &t->e30; break;
                case 2: e = &t->e40; break;
                default: e = &t->e20; break;
                }
                e->strength = s;
                e->source = source;
            }
        }
    }
}
