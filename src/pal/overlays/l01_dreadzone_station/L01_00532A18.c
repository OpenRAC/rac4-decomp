#include "pal/particle_pool.h"
#include "names/pal/game.h"

extern vu0_q func_L00_005EEBD0(f32, f32);
extern Particle D_L01_0022D610[128];

/* Initialize the first unused particle with a random velocity. */
void func_L01_00532A18(u8 *owner, const vu0_q *position, s32 value)
{
    Particle *p = D_L01_0022D610;

    do {
        if (p->owner == NULL) {
            p->value = value;
            p->owner = owner;
            p->position = *position;
            qzero(&p->velocity);
            p->velocity = func_L00_005EEBD0(0.10000001f, 0.20000002f);
            p->color = 0x800000;
            p->start = rand_range(0.1f, 0.3f);
            p->end = rand_range(0.4f, 0.5f);
            p->duration = p->life = (rand_int(25, 40) * 5 + 2) / 6;
            p->angle = rand_angle();
            p->spin = rand_range_signed(180.0f, 360.0f) * 0.017453292f * 0.020000001f;
            break;
        }
        p++;
    } while ((s32)p < (s32)&D_L01_0022D610[128]);
}
