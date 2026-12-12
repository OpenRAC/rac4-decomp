#include "pal/particle_pool.h"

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
            p->start = func_004725D8(0.1f, 0.3f);
            p->end = func_004725D8(0.4f, 0.5f);
            p->duration = p->life = (func_00472590(25, 40) * 5 + 2) / 6;
            p->angle = func_00472690();
            p->spin = func_00472630(180.0f, 360.0f) * 0.017453292f * 0.020000001f;
            break;
        }
        p++;
    } while ((s32)p < (s32)&D_L01_0022D610[128]);
}
