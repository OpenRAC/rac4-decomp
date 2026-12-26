/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 x, y, z;
    f32 step;
    f32 grow;
    u8 pad14;
    u8 spin;
    s16 rate;
    f32 alpha;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void platform_carry_point(void *, void *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Updates a flame particle: fades it in or out, moves and grows it, and frees it when its time is up. */
void particle_update_flame(Particle *p) {
    Motion *m;
    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    m = (Motion *)&p->motion;
    m->alpha += m->rate * 0.00061037f;
    p->color = (p->color & 0xFFFFFF) | ((s32)m->alpha << 24);
    { vu0_q v = join(vu0_load_pair(m->x, m->y), vu0_load_pair(m->z, 0));
      p->position = vu0_add_xyz(p->position, v); }
    *(f32 *)&m->z -= m->step;
    if (((f32 *)&p->position)[3] != 0.0f) {
        if (((f32 *)&p->position)[3] == 2.0f) {
            platform_carry_point(&p->position, &p->position, 0);
        }
        p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
    }
    p->angle += m->spin;
    p->size += m->grow;
}
