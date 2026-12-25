#include "common.h"
#include "names/game.h"

typedef struct Obj {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
} Obj;

typedef struct Entry {
    Obj *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Entry;

extern Entry D_00328548[];
extern s32 timer_tick(s32 *);

/* Clears the key when the object is NULL or its f20 is 0xFE/0xFD, or when `timer_tick`(&f8) returns nonzero. */
static inline void func_004EB600_check(Entry *p)
{
    Obj *o = p->f0;

    if (o == 0 || o->f20 == 0xFE || o->f20 == 0xFD) {
        p->f4 = 0;
        return;
    }
    if (timer_tick(&p->f8) != 0) {
        p->f4 = 0;
    }
}

/* For each of the 32 entries of D_00328548 holding key, clears the key if f34 lacks 0x1000 or the check above says so. */
void func_004EA6D0(s32 key)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_00328548[i].f4 == key) {
            if (!(D_00328548[i].f0->f34 & 0x1000)) {
                D_00328548[i].f4 = 0;
            } else {
                func_004EB600_check(&D_00328548[i]);
            }
        }
    }
}
