/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad[0x20];
    u8 initialized;
    u8 gap[0x9f];
    vu0_q basis[3];
} Object;
extern void *D_L01_00222B9C;
extern void func_L01_003E3070(Object *);
extern void func_004493E8(void **, void (*)(Object *), Object *);
void func_L01_003E3010(Object *p)
{
    /* The 32-byte frame saves ra at +0x10, leaving a quadword for the basis update. */
    vu0_q scratch[1];
    if (!p->initialized) {
        vu0_q *m = p->basis;
        vu0_q z = vu0_rotated_axis();
        vu0_q y = vu0_rotate_lanes(z);
        m[2] = z;
        m[1] = y;
        m[0] = vu0_rotate_lanes(y);
        p->initialized = 1;
    }
    func_004493E8(&D_L01_00222B9C, func_L01_003E3070, p);
}
