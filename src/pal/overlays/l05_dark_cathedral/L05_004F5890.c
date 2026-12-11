/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "pal/object_callback.h"

typedef struct MoverVars {
    vu0_q velocity;
    s16 timer;
} MoverVars;

typedef struct MoverObject {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    MoverVars *vars;
} MoverObject;

extern PalObjectCallbackNode *D_L01_00222B98;
extern s32 func_00453D20(s16 *);
extern void func_00474BB0(void *, vu0_q, int, int, float, float, float, int, int);
extern void func_0046BDD0(void *);
extern void func_L05_004F5928(void *);

/* Moves the object by its velocity; when the timer runs out, spawns the effect and releases it, else queues func_L05_004F5928. */
void func_L05_004F5890(MoverObject *o)
{
    MoverVars *vars = o->vars;
    vu0_q pos;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(o->position), "j"(vars->velocity));
    o->position = pos;
    if (func_00453D20(&vars->timer) != 0) {
        func_00474BB0(o, o->position, 1, 0, 0.5f, 1.0f, 1.0f, 1, 0);
        func_0046BDD0(o);
    } else {
        func_004493E8(&D_L01_00222B98, func_L05_004F5928, o);
    }
}
