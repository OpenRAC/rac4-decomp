/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars {
    s32 x0;
    f32 x4;
    f32 baseHeight;
    s16 xC;
    u8 padE[0x1C - 0xE];
    s32 x1C;
    s32 x20;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Model;

typedef struct Moby {
    u8 pad0[0x10];
    union {
        vu0_q vector;
        vu0_f4 components;
    } position;
    u8 x20;
    u8 pad21[2];
    u8 x23;
    Model *model;
    u8 pad28[0x31 - 0x28];
    u8 x31;
    u16 x32;
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0xAC - 0x74];
    Vars *xAC;
    u8 padB0[0xE];
    u8 xBE;
    u8 padBF[0xF8 - 0xBF];
    f32 yaw;
} Moby;

extern f32 math_cos(f32 angle);
extern void moby_set_state(Moby *, s32, s32);

/* Save the original height and enter state 1 with the yaw-dependent Z offset. */
void checkpoint_init(Moby *m)
{
    Vars *v = m->xAC;
    f32 scale = 1.35f;
    f32 initialHeight;
    f32 cosine;
    f32 height;

    do {
        initialHeight = m->position.components.z;
        m->x70 = m->model->scale * scale;
    } while (0);
    v->baseHeight = initialHeight;
    cosine = math_cos(m->yaw);
    height = (v->baseHeight + 3.0f) + cosine * 0.5f;
    m->position.vector = vu0_set_zf(m->position.vector, height);

    v->x20 = -1;
    v->x4 = 0.0f;
    m->x31 = 0;
    m->x32 = 0xFF;
    m->x34 |= 0x2001;
    moby_set_state(m, 1, -1);
}
