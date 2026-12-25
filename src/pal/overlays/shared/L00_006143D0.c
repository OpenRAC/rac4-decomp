/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[4];
    u32 color;
    u8 frame;
    u8 pad09;
    s16 timer;
    f32 size;
    vu0_q position;
    vu0_q speed;
} Particle;

extern s32 func_00453D20(s16 *);
extern void func_004915B0(Particle *);

/* Moves a particle that slows down, falls, fades and grows, until its time or its colour runs out. */
void func_L00_006143D0(Particle *p) {
    p->speed = vu0_scale_xyz(p->speed, vu0_const_x(0x3F733333));
    p->speed = vu0_add_z(p->speed, vu0_const_x(0x3B03126F));
    p->position = vu0_add_xyz(p->position, p->speed);
    p->color += 0xFE000000;
    if ((p->color & 0xFF000000) - 1 > 0x5EFFFFFF || func_00453D20(&p->timer)) {
        func_004915B0(p);
        return;
    }
    p->frame++;
    p->size += (210000.0f - p->size) * 0.07f;
}
