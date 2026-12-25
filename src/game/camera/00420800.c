/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x70];
    u8 *f70;
} Type1;

extern void func_0041FD80(void *arg0, u128 *arg1);

static __inline__ void add_xyz(vu0_q *out, vu0_q *a, vu0_q *b)
{
    vu0_q sum;
    __asm__("vadd.xyz %0, %2, %1" : "=j"(sum) : "j"(*b), "0"(*a));
    *out = sum;
}

/* Stores pos plus (xyz) an offset chosen by kind in out: the vector from func_0041FD80 for kind 1, else the one at camera->f70 + 0x60. Returns 0 for kinds 3 to 7, else 1. */
s32 func_00420800(Type1 *camera, vu0_q *position, vu0_q *out, s32 kind)
{
    u128 local;
    s32 result = 1;
    vu0_q *offset = (vu0_q *)(camera->f70 + 0x60);

    switch (kind) {
    case 6:
    case 7:
        add_xyz(out, position, offset);
        result = 0;
        break;
    case 3:
    case 4:
    case 5:
        add_xyz(out, position, offset);
        result = 0;
        break;
    case 1:
        func_0041FD80(camera, &local);
        add_xyz(out, position, (vu0_q *)&local);
        break;
    default:
        add_xyz(out, position, offset);
        break;
    }
    return result;
}
