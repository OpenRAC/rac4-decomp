/* Not matching yet: BYTES 8/348 (2 words differ) (tools/try_func.py func_L01_0048F680 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x174];
    s32 f174;
} Type3;

typedef struct {
    u8 pad0[0x10];
    void *f10;
    Type3 *f14;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Type1 *fAC;
    u8 padB0[0x40];
    vu0_q fF0;
} Type2;

extern s32 func_L01_0056B748(void *);
extern void func_L01_0056F298(void *, void *, vu0_q, vu0_q *, s32, void *);
extern void func_0047B320(Type2 *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_0043D940(s32, vu0_q, s32, f32, f32, f32);
extern void func_L01_0048F7E0(Type2 *self);

/* A quadword zero that is made where it is written. */
static __inline__ vu0_q zero_here(void) {
    vu0_q r;
    s32 a;

    __asm__("por %0, $0, $0" : "=r"(r), "=l"(a));
    return r;
}

/* Bursts the object: drops what it still holds, one per bit of the mask, then hides it with sparks, a shake and particles. */
void func_L01_0048F680(Type2 *self) {
    Type1 *vars = self->fAC;
    s32 mask = vars->f14->f174;
    s32 i = 0;
    s32 count = 0;

    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    while (!func_L01_0056B748(vars->f14) && i < count) {
        vu0_q target = self->f10;
        vu0_q turn[1];

        turn[0] = self->fF0;

        func_L01_0056F298(vars->f10, vars->f14, target, turn, 3, NULL);
        i++;
    }
    func_0047B320(self, 0xFFFF, zero_here(), 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
    self->f34 |= 1;
    self->f31 = 0;
    self->f98 = 0;
    func_0043D940(0x1E, self->f10, 0, 0.5f, 32.0f, 64.0f);
    func_L01_0048F7E0(self);
}
