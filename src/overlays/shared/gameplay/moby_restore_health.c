#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 pad[0x2B];
    void *pvars;
} Moby;

typedef struct {
    f32 health;
    s32 max_health;
} L11Sub;

typedef struct {
    s32 pad[0x14];
    L11Sub sub;
} Type2;

extern void func_0053D128();

/* Restores the health at pvars+0x50 to the maximum at +0x54, raising a maximum below 2 to 50,
   then enters state 1. */
void moby_restore_health(Moby *moby) {
    Type2 *p = (Type2 *)moby->pvars;
    L11Sub *s = &p->sub;

    if (s->max_health < 2) {
        s->max_health = 0x32;
    }
    p->sub.health = (f32)s->max_health;
    func_0053D128(moby, 1, -1);
}
