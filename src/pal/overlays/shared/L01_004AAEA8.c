/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct DoorVars {
    u8 pad0[0x32E];
    s16 timer;
} DoorVars;

typedef struct DoorObject {
    u8 pad0[0xAC];
    DoorVars *vars;
} DoorObject;

extern f32 func_0046C940(void *);
extern void func_0046D160(void *, s32, vu0_q *);
extern f32 func_L01_005A9260(s32 selector);
extern void func_00474BB0(void *, vu0_q, int, int, float, float, float, int, int);
extern s32 func_00481A48(void *object, s32 mode, s32 temporary);
extern void func_0047BC80(void *a);

// Message handler: on msg 1, spawns an effect at the moby matrix origin plus its first row when the
// distance is in [14, 19], or sends mode 8 when it is 37 or more; on msg 4, runs func_0047BC80 once the
// timer has run out. Returns 1.
s32 func_L01_004AAEA8(DoorObject *o, s32 msg)
{
    DoorVars *vars = o->vars;

    if (msg == 1) {
        f32 dist = func_0046C940(o);
        if (dist >= 14.0f && dist <= 19.0f) {
            vu0_q mtx[4];
            vu0_q pos;
            func_0046D160(o, 0, mtx);
            __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(mtx[3]), "j"(mtx[0]));
            func_00474BB0(o, pos, 0x800, 0, 0.5f, func_L01_005A9260(1), 2.0f, 1, 0);
        } else if (dist >= 37.0f) {
            func_00481A48(o, 8, 0);
        }
    } else if (msg == 4) {
        if (vars->timer <= 0) {
            func_0047BC80(o);
        }
    }
    return 1;
}
