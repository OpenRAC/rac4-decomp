/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "ee_color.h"
typedef struct {
    vu0_q velocity;
    s32 alpha, color, duration;
} Motion;
typedef struct {
    u32 pad, color;
    u8 frame, gap;
    s16 remaining;
    f32 angle;
    vu0_q pos;
    Motion motion;
} Particle;
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_004725D8(f32, f32);
/* The US symbol without the suffix is a different routine, mapped to PAL 0x004EFE10. */
extern void func_004EDD90(vu0_q *, vu0_q *, s32);
extern void func_L00_0067FDF0(s32, s32, void *);
extern s32 func_00453508(s16 *);
extern void func_00490AC8(Particle *);

void func_L00_00619390(Particle *p) {
    Motion *m = &p->motion;
    f32 fraction = (f32)p->remaining / m->duration;
    s32 alpha = (s32)(m->alpha * fraction);
    u32 color = func_00453C68(0, m->color, fraction * 0.5f);
    p->frame++;
    p->angle += func_004725D8(0.004f, 0.012f) * 210000.0f;
    p->pos = vu0_add_xyz(p->pos, p->motion.velocity);
    /* Apply 0.99 damping before transforming both vectors. */
    p->motion.velocity = vu0_scale_xyz(p->motion.velocity, vu0_scalar(0x3F7D70A4));
    func_004EDD90(&p->pos, &p->pos, 0);
    func_L00_0067FDF0((s32)&m->velocity, (s32)&m->velocity, NULL);
    p->color = color | ee_alpha(alpha);
    if (func_00453508(&p->remaining))
        func_00490AC8(p);
}
