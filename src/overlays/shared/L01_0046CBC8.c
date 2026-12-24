#include "pal/particle_pool.h"
#include "vu0_fixed.h"

extern Particle D_L01_00399C90[128];

/* Initialize the first unused particle and increment its owner's active count. */
void func_L01_0046CBC8(u8 *owner, const vu0_q *position, s32 value)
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
            p->start = func_004725D8(0.1f, 0.2f);
            p->end = func_004725D8(0.3f, 0.4f);
            p->duration = p->life = func_00472590(25, 40);
            p->angle = func_00472690();
            p->spin = func_00472630(180.0f, 360.0f) * 0.017453292f * 0.016666668f;
            (*count)++;
            break;
        }
        p++;
    } while ((s32)p < (s32)&D_L01_00399C90[128]);
}
