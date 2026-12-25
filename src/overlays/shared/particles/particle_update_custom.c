#include "common.h"
#include "names/game.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_00474328 (src/levels/shared/L01_004729D8.c, GPL-3.0), the same code in both games. */

typedef struct ParticleOps ParticleOps;
typedef struct {
    s32 pad;
    ParticleOps *ops;
} CustomVars;
struct ParticleOps {
    s32 pad[5];
    void (*fn)(u8 *a0, CustomVars *s);
};
extern s32 timer_tick_short(void *p);
extern void particle_free(u8 *a0);
/* Frees the particle when its timer ends, otherwise calls the callback held in its data block at
   +0x20. */
void particle_update_custom(u8 *particle)
{
    CustomVars *vars = (CustomVars *)(particle + 32);
    if (vars != 0) {
        if (timer_tick_short(particle + 10)) {
            particle_free(particle);
        } else if (vars->ops != 0) {
            vars->ops->fn(particle, vars);
        }
    }
}
extern void particle_free(u8 *);
