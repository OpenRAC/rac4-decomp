#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[4];
    f32 f4;
    u8 pad8[4];
    s16 fC;
} Type3;

extern void charging_shield_draw_fan(vu0_q *, s32, f32, f32);

/* Copy three 128-bit rows. */
static inline void copy_rows(vu0_q *dst, vu0_q *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

/* Call `charging_shield_draw_fan` on a copy of the three rows at arg0+0xC0 and the position at arg0+0x10. */
void charging_shield_draw_glow(u8 *arg0) {
    vu0_q m[4];
    Type3 *p = *(Type3 **)(arg0 + 0xAC);

    copy_rows(m, (vu0_q *)(arg0 + 0xC0));
    m[3] = *(vu0_q *)(arg0 + 0x10);
    charging_shield_draw_fan(m, p->fC, p->f4, *(f32 *)(arg0 + 0xF8));
}
