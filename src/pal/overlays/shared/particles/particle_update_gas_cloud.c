#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    f32 start_size;
    f32 end_size;
    s32 start_color;
    s32 end_color;
    f32 inverse_duration;
} GasCloudVars;
typedef struct {
    char pad0[0x4];
    s32 color;
    char pad8[0xA - 0x8];
    s16 life;
    f32 size;
    char position[0x20 - 0x10];
    GasCloudVars sub;
} GasCloudParticle;
extern void platform_carry_point(void *, void *, s32);
extern s32 color_mix_pal(s32, s32, f32);
extern void particle_free(GasCloudParticle *);
extern s32 timer_tick_short(s16 *);

/* Updates a gas cloud: blends its color and size from start to end over its life and frees it
   when the timer ends. From rac3-decomp's func_L01_0046B3A8. */
void particle_update_gas_cloud(GasCloudParticle *particle) {
    GasCloudVars *vars;
    f32 life_fraction;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
        return;
    }
    vars = &particle->sub;
    platform_carry_point(particle->position, particle->position, 0);
    life_fraction = particle->life * vars->inverse_duration;
    particle->color = color_mix_pal(vars->end_color, vars->start_color, life_fraction);
    particle->size = ((particle->sub.start_size - vars->end_size) * life_fraction + vars->end_size) * 210000.0f;
}
