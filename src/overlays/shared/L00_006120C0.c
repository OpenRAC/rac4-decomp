/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
typedef struct { vu0_q v; } Vec;
typedef struct { Vec vel; u8 kind,b,c,count,phase,life,alpha,pad; int arg; f32 scale; } State;
typedef struct { u8 pad[2],frame,id; u32 color; u8 angle,tag; s16 time; f32 size; Vec pos; State state; } Particle;
extern u8 *func_L00_00611EC8(u8 *,u8,u8,u8,u8,u8,s32,f32,f32);
extern vu0_q func_00477B90(f32);
extern u32 func_00453C68(u32,u32,f32);
extern int func_00453508(s16 *);
extern void func_00490AC8(Particle *);
extern int func_001633D0(void);
extern u8 *D_L00_00276800[];
extern Particle *D_L00_00222558;
void func_L00_006120C0(Particle *p) {
    State *s = &p->state;
    f32 t;
    int i;
    Vec v;
    switch (s->phase) {
    case 0:
        {
            f32 x = (f32)s->b - p->time;
            x /= s->b;
            p->color = func_00453C68(0xFF4080FF,0,x);
        }
        if (func_00453508(&p->time)) {
            if (s->kind == 1) func_00490AC8(p);
            else {
                s->phase = 1;
                p->time = s->c;
            }
        }
        break;
    case 1:
        for (i=0;i<s->count;i++) {
            f32 fade;
            v = p->pos;
            v.v = func_00477B90(0.05f);
            fade = 1.0f;
            if (p->time < 10) fade = p->time / 10.0f;
            func_L00_00611EC8((u8 *)&v,2,s->b,s->c,s->count,s->life,s->arg,s->scale,fade);
        }
        if (func_00453508(&p->time)) func_00490AC8(p);
        break;
    case 2:
        p->pos.v = vu0_add_xyz(p->pos.v,p->state.vel.v);
        t = p->time;
        t = s->life - t; t /= s->life;
        p->color = func_00453C68(((u32)s->alpha<<24)|0x4060,ee_rgb(255,175,143),t);
        if (t < 0.6f) p->size += 9030.0f;
        else p->size -= 16800.0f;
        p->frame = D_L00_00276800[0][func_001633D0() & 7];
        p->angle = ((p-D_L00_00222558)&1) ? p->angle+1 : p->angle-1;
        if (func_00453508(&p->time)) func_00490AC8(p);
        break;
    }
}
