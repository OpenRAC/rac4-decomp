/* Not matching yet: BYTES 70/344 (29 words differ) (tools/try_func.py func_L01_00530638 --diff). Not part of the build. */
/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q offset;
    f32 turn;
    f32 spin;
    s32 life;
    u8 *owner;
    f32 radius;
    char pad[0xC];
} Spiral;

extern Spiral D_0022D090[];
extern f32 func_00472690(void);
extern f32 func_00472630(f32, f32);
extern f32 func_004725D8(f32, f32);

static __inline__ vu0_q cross_copy(vu0_q old, vu0_q a, vu0_q b) {
    vu0_q r = old;
    s32 acc;

    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(r) : "l"(acc), "j"(b), "j"(a));
    return r;
}

/* Takes a free rising spiral for the owner, with a random turn, spin and radius, to the side of it. */
void func_L01_00530638(u8 *owner)
{
    vu0_q up = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
    vu0_q ones = vu0_ones();
    s32 i;

    i = 0;
next:
    {
        Spiral *spiral = &D_0022D090[i];
        if (spiral->owner == 0) {
            vu0_q position;
            f32 radius;

            spiral->owner = owner;
            spiral->turn = func_00472690();
            spiral->spin = func_00472630(1200.0f, 1400.0f) * 0.017453292f * 0.016666668f;
            spiral->life = 0x25;
            radius = func_004725D8(0.3f, 0.4f);
            spiral->radius = radius;
            position = *(vu0_q *)(owner + 0x10);
            up = vu0_add_xyz(position, up);
            position = cross_copy(position, up, position);
            spiral->offset = vu0_resize_by(&position, radius, ones);
            return;
        }
    }
    i++;
    if (i < 24) {
        goto next;
    }
}
