/* Not matching yet: BYTES 22/248 (15 words differ) (tools/try_func.py func_00474488 --diff). Not part of the build. */
#include "vu0.h"
typedef struct {
    vu0_q v0;
    s32 w10;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 w20;
    f32 f24;
    s32 w28;
} Src;
typedef struct {
    vu0_q v0;
    vu0_q v10;
    s32 w20;
    s32 flags;
    u8 b28;
    u8 b29;
    u16 h2A;
    f32 f2C;
    s32 w30;
    f32 f34;
    s32 w38;
    u8 *owner;
} Entry;
typedef struct {
    u8 pad0[20];
    s32 next;
} Ring;
extern Ring D_00239740;
extern Entry D_002397C0[];

/* Queues a hit on the object in the ring of 64, or adds its flags to the one already queued when that is the stronger. */
void func_00474488(u8 *a0, Src *a1) {
    s32 slot = D_00239740.next;
    s32 flags = 0;
    Entry *e;
    Entry *p;

    if (a0[0x2C] != 255) {
        p = &D_002397C0[a0[0x2C]];
        if (p->owner == a0) {
            if (p->f2C > a1->f1C) {
                p->flags |= a1->flags;
                return;
            }
            flags = p->flags;
        }
    }
    e = &D_002397C0[slot];
    qzero(&e->v0);
    D_002397C0[slot].v10 = a1->v0;
    e->flags = a1->flags | flags;
    e->w20 = a1->w10;
    e->b28 = a1->b18;
    e->b29 = a1->b19;
    e->h2A = a1->h1A;
    e->f2C = a1->f1C;
    e->f34 = a1->f24;
    e->w30 = a1->w20;
    e->owner = a0;
    e->w38 = a1->w28;
    a0[0x2C] = slot;
    D_00239740.next = (slot + 1) & 63;
}
