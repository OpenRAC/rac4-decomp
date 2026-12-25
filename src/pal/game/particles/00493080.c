/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q velocity;
    f32 red_fade;
    f32 green_fade;
    f32 blue_fade;
    f32 alpha;
} Vars;

typedef struct {
    u8 f0;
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

extern u8 *D_00270A7C[];
extern Particle *func_00491450(s32);
extern f32 func_00472EB8(f32, f32);
extern u32 color_from_floats(f32, f32, f32, f32);

/* Spawns a drop or spark at position moving at velocity with a fall rate: white at alpha 0.6 going one way in
 * colour or the other; a negative size picks a random one from 5000 to 30000. */
void func_00493080(vu0_q *position, vu0_q *velocity, s32 green, f32 size, f32 gravity) {
    Particle *p = func_00491450(0x19);

    if (p != 0) {
        Vars *vars;

        p->position = *position;
        vars = &p->vars;
        if (!green) {
            p->color = color_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            vars->red_fade = 1.0f;
            vars->green_fade = 1.0f;
            vars->blue_fade = 1.0f;
        } else {
            p->color = color_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            vars->red_fade = -1.0f;
            vars->green_fade = -1.0f;
            vars->blue_fade = -1.0f;
        }
        p->kind = 0x44;
        p->render = 0x48;
        p->blend = 0;
        if (size < 0.0f) {
            p->size = func_00472EB8(5000.0f, 30000.0f);
        } else {
            p->size = size;
        }
        p->angle = 0;
        p->texture = *D_00270A7C[0];
        vars->alpha = 0.6f;
        p->life = 0x43;
        vars->velocity = *velocity;
        vars->velocity = vu0_set_w(vars->velocity, vu0_upper((s64)*(s32 *)&gravity << 32));
    }
}
