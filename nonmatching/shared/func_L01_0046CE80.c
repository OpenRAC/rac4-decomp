/* Not matching yet: SIZE ours 204 / disc 208 (tools/try_func.py func_L01_0046CE80 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 inner;
    f32 outer;
    f32 f28;
    f32 f2C;
    s32 f30;
    s32 alpha;
    s32 color;
    s32 f3C;
    s32 f40;
    void *owner;
    s32 pad48[2];
} Glow;

s32 D_002218E0 = 0;
extern Glow D_00399C90[128];
extern void func_004FBA58(vu0_q pos, f32 radius, s32 color, s32 alpha, s32 a3, s32 a4, f32 f13, f32 depth);

/* Draws the two glows of each effect that belongs to the owner, at the effect's offset from it. */
void func_L01_0046CE80(u8 *owner) {
    Glow *p = D_00399C90;

    while (1) {
        if (p->owner == owner) {
            vu0_q base = *(vu0_q *)(owner + 0x10);
            vu0_q position = vu0_add_xyz(p->position, base);

            func_004FBA58(position, p->inner, 0x7F7F7F, p->alpha, D_002218E0, 2, p->f2C, 0.001f);
            func_004FBA58(position, p->outer, p->color, p->alpha >> 1, D_002218E0, 2, p->f2C, 0.001f);
        }
        p++;
        if ((s32)p >= (s32)(D_00399C90 + 128)) {
            break;
        }
    }
}
