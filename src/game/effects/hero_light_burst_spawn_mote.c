#include "pal/particle_pool.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

extern Particle hero_light_burst_motes[64];

/* Initialize the first unused particle and increment its owner's active count. */
void hero_light_burst_spawn_mote(u8 *owner, const vu0_q *position, s32 value)
{
    s32 *count = *(s32 **)(owner + 0xAC);
    Particle *p = hero_light_burst_motes;

    do {
        if (p->owner == NULL) {
            p->value = value;
            p->owner = owner;
            p->position = *position;
            p->color = 0x800000;
            qzero_r(&p->velocity);
            p->start = rand_range(0.1f, 0.3f);
            p->end = rand_range(0.4f, 0.5f);
            p->duration = p->life = rand_int(25, 40);
            p->angle = rand_angle();
            p->spin = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.016666668f;
            (*count)++;
            break;
        }
        p++;
    } while ((s32)p < (s32)&hero_light_burst_motes[64]);
}
