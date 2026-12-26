/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q velocity;
    s16 count;
    u8 kind;
    u8 copies;
    u8 state;
    u8 length;
    u8 alpha;
    u8 phase;
    s32 owner;
    f32 speed;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

typedef struct {
    vu0_q direction;
    s32 source;
    s32 flags;
    u8 kind;
    u8 count;
    u16 class;
    f32 damage;
    s32 f20;
} Hit;

extern s32 game_frame_count;
extern s32 local_hero;
extern s32 particle_pool;
extern u8 *D_00276800[];
extern s32 random_next_int(void);
extern s32 timer_tick_short(s16 *);
extern s32 color_mix(s32, s32, f32);
extern vu0_q vector_random_in_box(f32);
extern void particle_free(Particle *);
extern s32 coll_test_sphere(void *, s32, void *, void *, f32);
extern u8 *particle_type_51_spawn(vu0_q *, u8, u8, s16, u8, u8, s32, f32, f32);

/* State 0 is a flame's source: it spawns its copies every frame, weaker over its last 10 frames, and every tenth frame
 * hits what stands in it. State 1 is one copy: it moves on, changes colour, swells and then shrinks. */
void particle_update_flame_source(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q offset;
    Hit hit;
    f32 t;
    f32 scale;
    s32 i;
    vu0_q *at;

    switch (vars->state) {
    case 0:
        i = 0;
        if (vars->copies != 0) {
            do {
                at = &offset;
                offset = p->position;
                offset = vector_random_in_box(0.05f);
                scale = 1.0f;
                if (p->life < 10) {
                    scale = (f32)p->life / 10.0f;
                }
                i++;
                particle_type_51_spawn(at, 0, 1, vars->count, vars->copies, vars->length, vars->owner, vars->speed, scale);
            } while (i < vars->copies);
        }
        if (timer_tick_short(&p->life) != 0) {
            particle_free(p);
        }
        qzero_r(&hit.direction);
        hit.source = *(s32 *)(local_hero + 0x2EF0);
        hit.f20 = 0;
        hit.flags = 0x800;
        hit.kind = 2;
        hit.class = 0x820;
        hit.count = 1;
        hit.damage = 1.0f;
        if ((game_frame_count + vars->phase) % 10 == 0) {
            coll_test_sphere(&p->position, 0x1000, 0, &hit, 0.2f);
        }
        return;
    case 1:
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        t = ((f32)vars->length - (f32)p->life) / (f32)vars->length;
        p->color = color_mix((vars->alpha << 24) | 0x4060, 0x8FAFFF, t);
        if (t < 0.6f) {
            p->size = p->size + 9030.0f;
        } else {
            p->size = p->size - 16800.0f;
        }
        p->texture = D_00276800[0][random_next_int() & 7];
        if ((((s32)p - particle_pool) >> 6) & 1) {
            p->angle = p->angle + 1;
        } else {
            p->angle = p->angle - 1;
        }
        if (timer_tick_short(&p->life) != 0) {
            particle_free(p);
        }
        return;
    }
}
