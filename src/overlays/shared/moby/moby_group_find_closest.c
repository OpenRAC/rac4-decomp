/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20;
    u8 group;
    u8 pad22[0xBC - 0x22];
    s16 oclass;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct {
    s32 f0;
    void *f4;
    s32 f8;
    s32 (*fC)(Moby *);
    s32 (*f10)(Moby *);
} Handler;

extern s32 moby_group_last_index;
extern Moby *moby_array;
extern s16 *moby_group_lists[];
extern void *class_vtable_get(s32, s32, s32);
extern s32 squad_command_find_claimer(Moby *);

/* Returns the closest other moby of the group that its handler and the target test allow. */
Moby *moby_group_find_closest(Moby *self)
{
    s16 *p;
    Moby *m;
    Moby *best;
    Handler *h;
    f32 bestDist;
    f32 dist;
    vu0_q scratch[2];

    if (self == NULL)
        return NULL;
    best = NULL;
    p = moby_group_lists[self->group];
    bestDist = 999999.875f;
    for (; self->group != 0xFF && moby_group_last_index >= self->group && p != NULL && (p[-1] >= 0 || p == moby_group_lists[self->group]); p++) {
        m = &moby_array[*p & 0x7FFF];
        if (m == NULL)
            break;
        if (m != self) {
            h = class_vtable_get(m->oclass, 0xC, 0x28);
            if (h != NULL) {
                { vu0_q d;
                    __asm__("lqc2 $vf2, %3\n\tlqc2 %0, %2\n\tvsub.xyz %0, %0, $vf2\n\tvmul.xyzw %0, %0, %0\n\tvaddy.x %0, %0, %0y\n\tnop\n\tnop\n\tvsqrt Q, %0x\n\tsqc2 %0, %1\n\tvwaitq\n\tvaddq.x %0, $vf0, Q" : "=&j"(d), "=m"(scratch[0]) : "m"(self->pos), "m"(m->pos) : "vf2"); scratch[1] = d; }
                dist = vu0_read_x(scratch[1]);
                if (!h->fC(m) && !h->f10(m) && !squad_command_find_claimer(m) && dist < bestDist) {
                    best = m;
                    bestDist = dist;
                }
            }
        }
    }
    return best;
}
