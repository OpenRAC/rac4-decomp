/* PAL SCES_532.85 near miss. BYTES 6/312 (2 words differ).
 * First differing words at +0x7C, +0x80.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_00428C08 nonmatching/pal/game/func_00428C08.c --diff
 */
#include "ee_masks.h"
#include "vu0.h"

typedef struct {
    vu0_q position, velocity;
    f32 size, scale, speed, angle;
    s32 kind, pad, flags, life, total;
    u8 *owner;
    u8 tail[8];
} Entry;
extern Entry D_00223200[64];
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472F70(void);
extern f32 func_00472F10(f32, f32);

void func_00428C08(u8 *owner, vu0_q *pos, s32 kind) {
    Entry *p;
    s32 *count = *(s32 **)(owner + 0xAC);
    p = D_00223200;
    do {
        if (!p->owner) {
            p->kind = kind;
            p->owner = owner;
            p->position = *pos;
            p->flags = ee_set_flag(0, 23);
            qzero(&p->velocity);
            p->size = func_00472EB8(0.1f, 0.3f);
            p->scale = func_00472EB8(0.4f, 0.5f);
            p->total = p->life = (5 * func_00472E70(25, 40) + 2) / 6;
            p->angle = func_00472F70();
            p->speed = func_00472F10(180.0f, 360.0f) * 0.0174532924f * 0.0200000014f;
            ++*count;
            break;
        }
    } while ((s32)++p < (s32)(D_00223200 + 64));
}
