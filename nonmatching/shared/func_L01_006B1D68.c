/* Not matching yet: BYTES 18/636 (tools/try_func.py func_L01_006B1D68 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2  */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"

typedef struct { u8 p0[0x2C8]; s32 f2C8; } Vehicle;
typedef struct { u8 p0[0x67]; u8 f67; } Obj;

extern s32 D_00172378[];
extern s32 func_00472560(s32);
extern f32 func_004725D8(f32, f32);
extern void func_0046C978(Obj *, s32, vu0_q *);
extern void func_L01_0042ED18(vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern s32 D_00222B50;
f32 D_00220880 = 0;
f32 D_00220884 = 0;
f32 D_00220888 = 0;

static __inline__ u64 pairf(f32 hi, f32 lo) { u64 r; s32 a, b; __asm__("pextlw %0, %3, %4" : "=r"(r), "=r"(a), "=r"(b) : "r"(hi), "r"(lo)); return r; }
static __inline__ u64 pairi(s32 hi, f32 lo) { u64 r; s32 a, b; __asm__("pextlw %0, %3, %4" : "=r"(r), "=r"(a), "=r"(b) : "r"(hi), "r"(lo)); return r; }
static __inline__ u64 xy0(void) { u64 p; s32 x, y; __asm__("li %1, 0\n\tli %0, 0\n\tpextlw %2, %0, %1" : "=r"(y), "=r"(x), "=r"(p)); return p; }

/* While the moby is in state 9 with time left, emits particles at three of its points and, at one picked at random, a small explosion. */
void func_L01_006B1D68(Vehicle *vehicle, Obj *moby, s32 choices, s32 *ids)
{
    s32 i;
    s32 burst;
    vu0_q point;
    vu0_q vel;
    f32 size;

    if (moby->f67 != 9) {
        return;
    }
    if (vehicle->f2C8 - 100 < D_00172378[0]) {
        return;
    }
    burst = func_00472560(15) ? -1 : func_00472560(choices);
    vel = vu0_pack(xy0(), pairi(0, D_00220888 * (1.0f / 60.0f)));
    for (i = 0; i < 3; i++, ids++) {
        size = func_004725D8(D_00220880, D_00220880 + 0.3f);
        func_0046C978(moby, *ids, &point);
        func_L01_0042ED18(point, vel, -100000.0f, size, D_00220884, 10, 2, 0, 2, 0x40, 0);
        func_L01_0042ED18(point, vel, -100000.0f, size, D_00220884, 20, 2, 0, 2, 0x40, 0);
        if (burst == i) {
            func_0041B500(*(PalEffectQuad *)&point, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                *(PalEffectQuad *)&D_00222B50);
        }
    }
}
