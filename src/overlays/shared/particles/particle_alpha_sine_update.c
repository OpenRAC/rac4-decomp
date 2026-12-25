#include "common.h"
#include "names/game.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_0046FA88 (src/levels/shared/L01_0046A938.c, GPL-3.0), the same code in both games. */

typedef struct {
    f32 target;
    f32 time_left;
    s32 b;
    s32 amplitude;
    f32 scale;
} Sub;
typedef struct {
    char pad0[0x4];
    s32 color;
    char pad8[0xA - 0x8];
    s16 life;
    f32 out;
    char vec[0x20 - 0x10];
    Sub sub;
} Obj;
extern f32 math_sin(f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Obj *);
/* Sets the particle's alpha to a sine of its remaining time and frees it when the timer ends. */
void particle_alpha_sine_update(Obj *particle) {
    if (particle != 0) {
        Sub *vars = &particle->sub;
        if (timer_tick_short((s16 *)&vars->time_left) != 0) {
            particle_free(particle);
        } else {
            f32 angle = (f32)*(s16 *)((u8 *)vars + 4) / (f32)*(s16 *)((u8 *)vars + 6) * 6.2831855f;
            f32 x;
            s32 color;
            x = (f32)vars->amplitude * math_sin(angle);
            color = particle->color;
            particle->color = (color & 0xFFFFFF) + ((s32)__builtin_fabsf(x) << 24);
        }
    }
}
