/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[8];
    f32 green;
    f32 alpha;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Fades out while it grows, turns bluer and slows down; frees itself once invisible or at its end. */
void particle_update_blueing_fade(Particle *p) {
    Vars *vars = &p->vars;

    vars->alpha += -0.048f;
    if (vars->alpha <= 0.0f || timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        p->size += 14400.001f;
        if (vars->green < 0.225f) {
            vars->green += 0.058080003f;
        }
        p->color = (p->color & 0xFFFF) | (((s32)(vars->green * 255.0f) & 255) << 16) | ((s32)(vars->alpha * 255.0f) << 24);
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        p->vars.velocity = vu0_scale_xyz(p->vars.velocity, vu0_const_x(0x3F6147AE));
        p->angle--;
    }
}
