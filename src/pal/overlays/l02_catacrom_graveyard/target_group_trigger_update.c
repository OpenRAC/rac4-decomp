#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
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
    s32 collision;
    u8 pad9C[0x10];
    Vars *pvars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

typedef struct ClassHookTable {
    u8 pad0[4];
    s32 (*x4)(void *);
} ClassHookTable;

extern s32 target_group_trigger_init(Moby *);
extern void moby_explode_debris_l02(Moby *);
extern ClassHookTable *class_vtable_get_pal(s32, s32, s32);
extern void moby_delete_pal(void *);
extern s32 timer_tick_pal(s32 *);
extern void func_00474368(void *, s32, s32);
extern void camera_scene_start(s32);
extern s32 camera_scene_chain_is_done(s32);
extern s32 moby_spawn_copy(Moby *, s32, s32);
extern s16 *moby_group_lists[];
extern u8 *moby_array;
s32 moby_group_last_index = 0;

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
   finishes once `camera_scene_chain_is_done` reports the event over. */
void target_group_trigger_update(Moby *moby)
{
    Vars *pvars = moby->pvars;
    s16 *p;
    s16 *q;
    u8 *o;
    ClassHookTable *table;
    s32 all_done;

    if (target_group_trigger_init(moby) != 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (pvars->group == -1) {
            return;
        }
        all_done = 1;
        for (p = moby_group_lists[pvars->group];
             (pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_last_index && p != 0 &&
             (p[-1] >= 0 || p == moby_group_lists[pvars->group]);
             p++) {
            o = moby_array + ((*p & 0x7FFF) << 8);
            if (o == 0) {
                break;
            }
            table = class_vtable_get_pal(0x26EB, 0x14, 8);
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
                camera_scene_start(pvars->event_id);
            }
        }
        if (timer_tick_pal(&pvars->delay_timer) == 0) {
            return;
        }
        func_00474368(moby, 3, -1);
        return;
    case 3:
        if (first(moby)) {
            for (q = moby_group_lists[pvars->group];
                 (pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_last_index && q != 0 &&
                 (q[-1] >= 0 || q == moby_group_lists[pvars->group]);
                 q++) {
                u8 *t = moby_array + ((*q & 0x7FFF) << 8);

                if (t == 0) {
                    break;
                }
                moby_delete_pal(t);
            }
            moby_explode_debris_l02(moby);
            moby_spawn_copy(moby, 0x274B, 0);
            moby->visible = 0;
            moby->flags |= 1;
        }
        if (pvars->event_id == -1 || camera_scene_chain_is_done(pvars->event_id) != 0) {
            table = class_vtable_get_pal(0x20ED, 0x12, 8);
            if (table != 0) {
                ((void (*)(void))table->x4)();
            }
            moby->visible = 0;
            moby->collision = 0;
            moby->flags |= 3;
            func_00474368(moby, 4, -1);
        }
        return;
    }
}
