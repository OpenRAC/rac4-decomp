#include "common.h"

#include "vu0.h"
#include "names/levels.h"
extern void func_L00_005DE048(void *, s32, void *);
extern void func_L00_0061BE30(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

typedef struct B {
    u32 pad0[0xAC / 4];
    void *fAC;
    u32 pad1[0x3A0 / 4];
    void *link;
    u32 pad2[6];
    s16 glow_timer;
} B;

typedef struct A {
    u32 pad[0xAC / 4];
    B *pvars;
} A;

/* Draws a glow at joint 0 of the linked moby that shrinks as the timer at +0x46C nears 120. */
void flying_rider_draw_charge_glow(A *moby) {
    u8 buf[32];
    B *vars;
    f32 remaining;
    f32 size;

    vars = moby->pvars;
    remaining = 1.0f;
    remaining = remaining - ((f32)vars->glow_timer / 120.0f);
    func_L00_005DE048(vars->link, 0, buf);
    size = remaining * 210000.0f;
    qzero(buf + 16);
    func_L00_0061BE30(buf, buf + 16, 2, 0, 0x80204080, 0x80204080, size, size, 0.0f, 0);
}
