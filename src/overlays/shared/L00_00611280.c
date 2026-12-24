/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    void *skip;
} Vars;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    u8 padC[4];
    vu0_q head;
    vu0_q tail;
    Vars vars;
} Particle;

extern vu0_q D_0023EB60;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, void *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Moves both ends of a streak; when the line between them hits something, the head stops there and it ends next tick. */
void func_L00_00611280(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q velocity = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));

    p->head = vu0_add_xyz(p->head, velocity);
    p->tail = vu0_add_xyz(p->tail, velocity);
    if (func_00453508(&p->life)) {
        func_00490AC8(p);
    } else if (func_00441088(&p->tail, &p->head, 0x1000, vars->skip, 0)) {
        p->head = D_0023EB60;
        p->life = 0;
    }
}
