/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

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

extern vu0_q coll_hit_point;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Moves both ends of a streak; when the line between them hits something, the head stops there and it ends next tick. */
void particle_update_streak_hit_stop(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q velocity = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));

    p->head = vu0_add_xyz(p->head, velocity);
    p->tail = vu0_add_xyz(p->tail, velocity);
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    } else if (coll_test_line(&p->tail, &p->head, 0x1000, vars->skip, 0)) {
        p->head = coll_hit_point;
        p->life = 0;
    }
}
