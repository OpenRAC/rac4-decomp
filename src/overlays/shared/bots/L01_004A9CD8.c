/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct PathNode {
    u8 pad0[0x10];
    u8 count;
} PathNode;

typedef struct PathList {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x34];
    PathNode *nodes[1];
} PathList;

typedef struct Target {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct LiftVars {
    u8 pad0[0x6C0];
    Target *f6C0;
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
    u8 pad55[0x98 - 0x55];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    LiftVars *vars;
} LiftObject;

extern vu0_q func_L01_004A9AD8(void *arg0);
extern void func_L01_004A36B0(void *, vu0_q);
extern f32 func_0046C060(void *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void moby_stop_action(void *object, s32 mode, s32 temporary);

/* Lift message handler: 0 moves to just above the target, 1 moves along the path with a vertical arc,
 * 4 clears the target. Returns 1. */
s32 func_L01_004A9CD8(LiftObject *o, s32 msg)
{
    LiftVars *vars = o->vars;
    vu0_q up;
    vu0_q pos;
    vu0_q cur;

    o->f48 = 0.3f;
    if (msg == 0) {
        pos = vars->f6C0->position;
        up = vu0_scalar(0x3F800000);
        cur = vu0_add_z(vu0_copy(pos), up);
        o->position = cur;
        vars->f700 = cur;
        func_L01_004A36B0(o, func_L01_004A9AD8(o));
    } else if (msg == 1) {
        f32 t;
        f32 lift;
        vu0_q delta;

        t = func_0046C060(o) / (f32)o->f24->nodes[o->f54]->count;
        pos = vector_lerp(vars->f700, vars->f6F0, t);
        lift = 1.0f - fabs_asm(1.0f - (t + t));
        lift *= lift;
        up = vu0_scalar(*(s32 *)&lift);
        cur = o->position;
        pos = vu0_add_z(pos, up);
        delta = vu0_sub_xyz(pos, cur);
        o->position = vu0_add_xyz(cur, delta);
        if (0.9f < t) {
            o->f98 = o->f24->f10;
            moby_stop_action(o, 0x11, 0);
        }
    } else if (msg == 4) {
        vars->f6C0 = 0;
    }
    return 1;
}
