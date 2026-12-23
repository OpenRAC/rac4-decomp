/* Not matching yet: BYTES 16/684 (6 words differ) (tools/try_func.py func_L00_006150F8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "vu0.h"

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

extern s32 D_0021DDB8;
extern s32 D_0021E698;
extern s32 D_00222558;
extern u8 *D_00276800[];
extern s32 func_001633D0(void);
extern s32 func_00453508(s16 *);
extern s32 func_00453C68(s32, s32, f32);
extern vu0_q func_00477B90(f32);
extern void func_00490AC8(Particle *);
extern s32 func_L00_005A7230(void *, s32, void *, void *, f32);
extern u8 *func_L00_00614F08(vu0_q *, u8, u8, s16, u8, u8, s32, f32, f32);

/* State 0 is a flame's source: it spawns its copies every frame, weaker over its last 10 frames, and every tenth frame
 * hits what stands in it. State 1 is one copy: it moves on, changes colour, swells and then shrinks. */
void func_L00_006150F8(Particle *p) {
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
                offset = func_00477B90(0.05f);
                scale = 1.0f;
                if (p->life < 10) {
                    scale = (f32)p->life / 10.0f;
                }
                i++;
                func_L00_00614F08(at, 0, 1, vars->count, vars->copies, vars->length, vars->owner, vars->speed, scale);
            } while (i < vars->copies);
        }
        if (func_00453508(&p->life) != 0) {
            func_00490AC8(p);
        }
        hit.f20 = 0;
        hit.source = *(s32 *)(D_0021E698 + 0x2EF0);
        hit.flags = 0x800;
        qzero(&hit.direction);
        hit.kind = 2;
        hit.class = 0x820;
        hit.count = 1;
        hit.damage = 1.0f;
        if ((D_0021DDB8 + vars->phase) % 10 == 0) {
            func_L00_005A7230(&p->position, 0x1000, 0, &hit, 0.2f);
        }
        return;
    case 1:
        p->position = vu0_add_xyz(p->position, p->vars.velocity);
        t = ((f32)vars->length - (f32)p->life) / (f32)vars->length;
        p->color = func_00453C68((vars->alpha << 24) | 0x4060, 0x8FAFFF, t);
        if (t < 0.6f) {
            p->size = p->size + 9030.0f;
        } else {
            p->size = p->size - 16800.0f;
        }
        p->texture = D_00276800[0][func_001633D0() & 7];
        if ((((s32)p - D_00222558) >> 6) & 1) {
            p->angle = p->angle + 1;
        } else {
            p->angle = p->angle - 1;
        }
        if (func_00453508(&p->life) != 0) {
            func_00490AC8(p);
        }
        return;
    }
}
