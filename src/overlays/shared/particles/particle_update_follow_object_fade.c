/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s16 fade;
    u8 kind;
    u8 carry;
    u8 *target;
    u8 pad8[8];
    f32 x, y, z;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[4];
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 game_state;
f32 D_0021ED34 = 0.0f;
extern void particle_free(Particle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Follows its object, fades out and frees itself; it has no size while the game is in mode 7. */
void particle_update_follow_object_fade(Particle *p) {
    Vars *vars = &p->vars;

    if (vars != 0) {
        if (game_state == 7) {
            D_0021ED34 = p->size;
            p->size = 0.0f;
        } else {
            p->size = D_0021ED34;
        }
        if (vars->kind != 1) {
            s32 alpha;

            if (vars->kind == 2) {
                f32 *by = &p->vars.x;
                vu0_q step = join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0));

                p->position = vu0_add_xyz(*(vu0_q *)(p->vars.target + 0x10), step);
            }
            alpha = p->color >> 24;
            alpha -= vars->fade;
            if (alpha <= 0) {
                particle_free(p);
                return;
            }
            p->color = (p->color & 0xFFFFFF) | (alpha << 24);
        }
        if (vars->carry != 0) {
            platform_carry_point(&p->position, &p->position, 0);
        }
    }
}
