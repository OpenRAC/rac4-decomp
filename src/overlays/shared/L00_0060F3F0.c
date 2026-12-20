/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mvu0-use-vf0-vf2 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L01_00469210 (src/levels/shared/L01_00465878.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

#include "vu0.h"

typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03 */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    f32 size;                      /* 0x0C */
    vu0_q position;                /* 0x10 */
} Particle_00469210;
typedef struct {
    vu0_q velocity;                /* 0x20 */
    f32 phase;                     /* 0x30 */
    s16 t34;                       /* 0x34 */
    s16 t36;                       /* 0x36 */
    u8 kind;                       /* 0x38 */
    u8 scale;                      /* 0x39 */
    u8 pad3A[2];
    s32 value;                     /* 0x3C */
} Debris_00469210;
extern u8 *D_00276748[];
extern u8 *func_00490968(s32);
extern u32 func_00476450(f32, f32, f32, f32);
extern f32 func_00472690(void);
extern u8 func_001633D0(void);
extern f32 func_004725D8(f32, f32);

u8 *func_L00_0060F3F0(vu0_q *position, vu0_q *velocity, u8 type, s32 value, u8 size, s32 render) {
    Particle_00469210 *p = (Particle_00469210 *)func_00490968(0x28);
    Debris_00469210 *d;
    if (p) {
        p->position = *position;
        d = (Debris_00469210 *)((u8 *)p + 0x20);
        d->velocity = *velocity;
        p->rgba = func_00476450(0.7f, 0.7f, 0.7f, 0.08f);
        p->flags = 0;
        p->render2 = ((render >> 5) << 4) + 4;
        p->render = 0x44;
        d->phase = func_00472690();
        p->spin = (s32)(d->phase * 256.0f);
        p->texture = D_00276748[0][func_001633D0() & 7];
        d->scale = size;
        d->kind = type;
        d->t34 = 0;
        d->t36 = 0;
        if (type < 5) {
            p->size = func_004725D8((d->scale * 0.03125f) * 21000.0f, (d->scale * 0.03125f) * 30000.0f);
            p->life = 18 - ((s32 (*)(void))func_001633D0)() % 15;
        } else {
            p->size = (d->scale * 0.03125f) * 30000.0f;
            p->life = 18;
        }
        d->value = value;
    }
    return (u8 *)p;
}
