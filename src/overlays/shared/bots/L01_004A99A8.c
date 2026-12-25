/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct PathNode {
    u8 pad0[0x10];
    u8 count;
} PathNode;

typedef struct PathList {
    u8 pad0[0x48];
    PathNode *nodes[1];
} PathList;

typedef struct LiftVars {
    u8 pad0[0x67A];
    u8 f67A;
    u8 pad67B[0x6C0 - 0x67B];
    s32 f6C0;
    u8 pad6C4[0x6F0 - 0x6C4];
    vu0_q f6F0;
    vu0_q f700;
} LiftVars;

typedef struct LiftObject {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    PathList *f24;
    u8 pad28[0x48 - 0x28];
    f32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 f54;
    u8 f55;
    u8 pad56[0x98 - 0x56];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    LiftVars *vars;
} LiftObject;

typedef struct Type2 {
    u8 pad0[0x2B0];
    s32 f2B0;
} Type2;

typedef struct Type1 {
    u8 pad0[0x2EF4];
    Type2 *f2EF4;
} Type1;

extern Type1 *current_hero;
extern vu0_q func_L01_004A9998(void *arg0);
extern void func_L01_004A36B0(void *, vu0_q);
extern f32 func_0046C060(void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* Lift message handler: 0 records the start position, 1 moves along the path with a vertical arc, 3 sets a flag. Returns 1. */
s32 func_L01_004A99A8(LiftObject *o, s32 msg)
{
    LiftVars *vars = o->vars;

    o->f48 = 0.3f;
    o->f55 |= 0x10;
    if (msg == 0) {
        o->f98 = 0;
        vars->f6C0 = current_hero->f2EF4->f2B0;
        vars->f700 = o->position;
    } else if (msg == 1) {
        f32 t;
        f32 lift;
        vu0_q pos;
        vu0_q rise;

        func_L01_004A36B0(o, func_L01_004A9998(o));
        t = func_0046C060(o) / (f32)o->f24->nodes[o->f54]->count;
        pos = vector_lerp(vars->f700, vars->f6F0, t);
        o->position = pos;
        lift = 1.0f - __builtin_fabsf(1.0f - (t + t));
        lift = lift * lift * 1.5f;
        /* qmtc2 takes a 64-bit GPR: widen the bits of lift to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, %0, %1x"
                : "+j"(pos), "=&j"(rise)
                : "r"((s64)*(s32 *)&lift));
        o->position = pos;
    } else if (msg == 3) {
        vars->f67A = 1;
    }
    return 1;
}
