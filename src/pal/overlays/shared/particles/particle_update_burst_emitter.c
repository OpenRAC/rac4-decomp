/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
typedef struct { vu0_q v; } Vec;
typedef struct { Vec vel; u8 kind,flash_frames,emit_frames,sparks_per_frame,phase,spark_life,alpha,pad; int arg; f32 scale; } BurstVars;
typedef struct { u8 pad[2],frame,id; u32 color; u8 angle,tag; s16 time; f32 size; Vec pos; BurstVars state; } Particle;
extern u8 *particle_spawn_burst_emitter(u8 *,u8,u8,u8,u8,u8,s32,f32,f32);
extern vu0_q vector_random_in_box(f32);
extern u32 color_mix_pal(u32,u32,f32);
extern int timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern int random_next_int(void);
extern u8 *D_L00_00276900[];
extern Particle *particle_pool_l00;
/* Updates a burst emitter or its spark by phase: 0 flashes, 1 throws sparks each frame, 2 moves
   a spark, recolors it and resizes it. Frees the particle when its phase ends. */
void particle_update_burst_emitter(Particle *p) {
    BurstVars *vars = &p->state;
    f32 age_fraction;
    int i;
    Vec v;
    switch (vars->phase) {
    case 0:
        {
            f32 x = (f32)vars->flash_frames - p->time;
            x /= vars->flash_frames;
            p->color = color_mix_pal(0xFF4080FF,0,x);
        }
        if (timer_tick_short(&p->time)) {
            if (vars->kind == 1) particle_free(p);
            else {
                vars->phase = 1;
                p->time = vars->emit_frames;
            }
        }
        break;
    case 1:
        for (i=0;i<vars->sparks_per_frame;i++) {
            f32 fade;
            v = p->pos;
            v.v = vector_random_in_box(0.05f);
            fade = 1.0f;
            if (p->time < 8) fade = p->time * 0.125f;
            particle_spawn_burst_emitter((u8 *)&v,2,vars->flash_frames,vars->emit_frames,vars->sparks_per_frame,vars->spark_life,vars->arg,vars->scale,fade);
        }
        if (timer_tick_short(&p->time)) particle_free(p);
        break;
    case 2:
        p->pos.v = vu0_add_xyz(p->pos.v,p->state.vel.v);
        age_fraction = p->time;
        age_fraction = vars->spark_life - age_fraction; age_fraction /= vars->spark_life;
        p->color = color_mix_pal(((u32)vars->alpha<<24)|0x4060,ee_rgb(255,175,143),age_fraction);
        if (age_fraction < 0.6f) p->size += 10836.001f;
        else p->size -= 20160.0f;
        p->frame = D_L00_00276900[0][random_next_int() & 7];
        p->angle = ((p-particle_pool_l00)&1) ? p->angle+1 : p->angle-1;
        if (timer_tick_short(&p->time)) particle_free(p);
        break;
    }
}
