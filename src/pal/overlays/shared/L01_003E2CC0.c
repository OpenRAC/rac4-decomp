/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad[0x20];
    u8 initialized;
    u8 gap[0x9f];
    vu0_q basis[3];
} Object;
extern void *D_L01_00222B9C;
extern void func_L01_003E2D20(Object *);
extern void func_004493E8(void **, void (*)(Object *), Object *);
void func_L01_003E2CC0(Object *p)
{
    /* The 32-byte frame saves ra at +0x10, leaving a quadword for the basis update. */
    vu0_q scratch[1];
    if (!p->initialized) {
        vu0_q *m;
        vu0_q x, y, z;
        p->initialized = 1;
        z = vu0_rotated_axis();
        y = vu0_rotate_lanes(z);
        x = vu0_rotate_lanes(y);
        m = p->basis;
        m[2] = z;
        m[1] = y;
        m[0] = x;
    }
    func_004493E8(&D_L01_00222B9C, func_L01_003E2D20, p);
}
