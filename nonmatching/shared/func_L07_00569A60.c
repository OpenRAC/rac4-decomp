/* Not matching yet: BYTES 2/440 (1 words differ) (tools/try_func.py func_L07_00569A60 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "vu0.h"

typedef struct {
    s32 *colors;
    s16 *size;
    s16 *life;
    s32 fC;
    s32 frames;
    f32 speed;
} Spec;

typedef struct {
    vu0_q velocity;
    Spec *spec;
    s16 age;
    s32 f18;
} Vars;

typedef struct {
    u8 f0;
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

extern u8 *D_00295470[];
extern Particle *func_00490968(s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_001633D0(void);
extern s32 func_L00_005FA0C0(s32, s32, f32);

/* Spawns a spark part of the way along direction: its colour, size, speed and life follow how far, by the spec. */
Particle *func_L07_00569A60(vu0_q *position, vu0_q *direction, Spec *spec, s32 additive, s32 a4) {
    Particle *p = func_00490968(0x56);

    if (p != 0) {
        Vars *vars;
        f32 r;
        f32 k;

        p->kind = 0xA0;
        p->render = additive != 0 ? 0x48 : 0x44;
        p->blend = 0;
        p->texture = *D_00295470[0];
        p->angle = func_001633D0();
        r = func_004725D8(0.0f, 1.0f);
        k = r / (f32)(spec->life[1] - spec->life[0]);
        p->color = func_L00_005FA0C0(spec->colors[0], spec->colors[1], k);
        p->size = ((f32)spec->size[0] + k * (f32)(spec->size[1] - spec->size[0])) * 1000.0f;
        p->position = vu0_add_xyz(*position, vu0_scale_xyz(*direction, vu0_float_x(r)));
        p->life = spec->frames - (r > 0.5f);
        vars = &p->vars;
        p->vars.velocity = vu0_scale_xyz(*direction, vu0_float_x(spec->speed * r));
        vars->f18 = a4;
        vars->spec = spec;
        vars->age = 0;
    }
    return p;
}
