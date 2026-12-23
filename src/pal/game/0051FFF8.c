/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct Target {
    u8 p0[0x10];
    vu0_q pos;
} Target;

typedef struct Player {
    vu0_q p0[2];
    vu0_q aim;
    u8 p30[0xA0 - 0x30];
    vu0_q pos;
    u8 pB0[0xB8 - 0xB0];
    f32 angle;
    u8 pBC[0x1790 - 0xBC];
    vu0_q target;
    f32 targetAngle;
    u8 p17A4[0x1810 - 0x17A4];
    vu0_q toTarget;
    u8 p1820[0x1834 - 0x1820];
    Target *locked;
    s32 lockDone;
    f32 lockAngle;
    u8 p1840[0x1848 - 0x1840];
    Target *held;
    u8 p184C[0x266D - 0x184C];
    u8 keepHeld;
    u8 p266E[0x2E08 - 0x266E];
    f32 trigger;
} Player;

extern void func_0051C2E8(Player *, s32, f32);
extern Target *func_00516EF8(Player *, f32, f32, vu0_q *, s32, s32, f32, f32);
extern f32 func_00454208(f32, f32);
extern void func_00525DE8(Player *, vu0_q *, vu0_q *, f32);

// Picks a lock-on target (the held one or a search result) and stores its angle and offset, else the aim vector.
void func_0051FFF8(Player *p, f32 a, f32 b, f32 c)
{
    vu0_q aim;
    vu0_q delta;
    f32 angle;
    Target *t;

    if (p->lockDone != 0)
        return;
    aim = p->aim;
    angle = p->angle;
    if (p->trigger > 0.5f) {
        func_0051C2E8(p, 0, 1.0f);
        p->lockDone = 1;
        aim = p->target;
        p->locked = NULL;
        angle = p->targetAngle;
    }
    if (p->keepHeld == 0 && p->held != NULL)
        t = p->held;
    else
        t = func_00516EF8(p, a, angle, &aim, -1, 0, b, c);
    if (t != NULL && (p->locked == NULL || p->lockDone != 0)) {
        p->lockAngle = func_00454208(vec_x(t->pos) - vec_x(p->pos), vec_y(t->pos) - vec_y(p->pos));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(delta) : "0"(t->pos), "j"(p->pos));
        p->toTarget = delta;
        p->locked = t;
        if (p->keepHeld != 0)
            p->held = t;
    } else {
        p->lockAngle = angle;
        p->toTarget = aim;
    }
    func_00525DE8(p, &p->toTarget, &p->toTarget, 0.0f);
}
