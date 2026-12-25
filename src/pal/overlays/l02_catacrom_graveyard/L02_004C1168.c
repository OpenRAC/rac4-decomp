#include "common.h"
#include "names/pal/levels.h"

typedef struct Vars {
    u8 pad0[0x60];
    s32 group;
    s32 delay_seconds;
    s32 event_id;
    s32 delay_timer;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x10];
    u8 visible;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9C[0x10];
    Vars *pvars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

typedef struct Hook {
    u8 pad0[4];
    s32 (*x4)(void *);
} Hook;

extern s32 func_L02_004C1490(Moby *);
extern void func_L02_004C1538(Moby *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_0046C6B0(void *);
extern s32 func_00453CE8(s32 *);
extern void func_00474368(void *, s32, s32);
extern void func_L01_005264B8(s32);
extern s32 func_L01_00526708(s32);
extern s32 moby_spawn_copy(Moby *, s32, s32);
extern s16 *D_00288C60[];
extern u8 *D_00222894;
s32 D_002228E0 = 0;

static inline s32 first(Moby *m)
{
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

/* Update of a trigger moby: waits until the class 0x26EB check passes for every moby of its
   group, waits a set delay and starts an event, then deletes the group and explodes, and
   finishes once func_L01_00526708 reports the event over. */
void func_L02_004C1168(Moby *moby)
{
    Vars *pvars = moby->pvars;
    s16 *p;
    s16 *q;
    u8 *o;
    Hook *table;
    s32 all_done;

    if (func_L02_004C1490(moby) != 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (pvars->group == -1) {
            return;
        }
        all_done = 1;
        for (p = D_00288C60[pvars->group];
             (pvars->group & 0xFF) != 0xFF && pvars->group <= D_002228E0 && p != 0 &&
             (p[-1] >= 0 || p == D_00288C60[pvars->group]);
             p++) {
            o = D_00222894 + ((*p & 0x7FFF) << 8);
            if (o == 0) {
                break;
            }
            table = func_0046DD08(0x26EB, 0x14, 8);
            if (table != 0 && table->x4 != 0) {
                if (table->x4(o) == 0) {
                    all_done = 0;
                }
            }
        }
        if (all_done == 0) {
            return;
        }
        func_00474368(moby, 2, -1);
        return;
    case 2:
        if (first(moby)) {
            pvars->delay_timer = (f32)pvars->delay_seconds * 50.0f;
            if (pvars->event_id != -1) {
                func_L01_005264B8(pvars->event_id);
            }
        }
        if (func_00453CE8(&pvars->delay_timer) == 0) {
            return;
        }
        func_00474368(moby, 3, -1);
        return;
    case 3:
        if (first(moby)) {
            for (q = D_00288C60[pvars->group];
                 (pvars->group & 0xFF) != 0xFF && pvars->group <= D_002228E0 && q != 0 &&
                 (q[-1] >= 0 || q == D_00288C60[pvars->group]);
                 q++) {
                u8 *t = D_00222894 + ((*q & 0x7FFF) << 8);

                if (t == 0) {
                    break;
                }
                func_0046C6B0(t);
            }
            func_L02_004C1538(moby);
            moby_spawn_copy(moby, 0x274B, 0);
            moby->visible = 0;
            moby->flags |= 1;
        }
        if (pvars->event_id == -1 || func_L01_00526708(pvars->event_id) != 0) {
            table = func_0046DD08(0x20ED, 0x12, 8);
            if (table != 0) {
                ((void (*)(void))table->x4)();
            }
            moby->visible = 0;
            moby->x98 = 0;
            moby->flags |= 3;
            func_00474368(moby, 4, -1);
        }
        return;
    }
}
