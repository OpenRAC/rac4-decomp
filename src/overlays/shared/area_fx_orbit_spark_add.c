#include "pal/particle_pool.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

extern Particle D_L01_00399C90[128];

/* Initialize the first unused particle and increment its owner's active count. */
void area_fx_orbit_spark_add(u8 *owner, const vu0_q *position, s32 value)
{
    s32 *count = *(s32 **)(owner + 0xAC);
    Particle *p = D_L01_00399C90;

    do {
        if (p->owner == NULL) {
            p->value = value;
            p->owner = owner;
            p->position = *position;
            p->color = 0x204060;
            qzero_r(&p->velocity);
            p->start = rand_range(0.1f, 0.2f);
            p->end = rand_range(0.3f, 0.4f);
            p->duration = p->life = rand_int(25, 40);
            p->angle = rand_angle();
            p->spin = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.016666668f;
            (*count)++;
            break;
        }
        p++;
    } while ((s32)p < (s32)&D_L01_00399C90[128]);
}
