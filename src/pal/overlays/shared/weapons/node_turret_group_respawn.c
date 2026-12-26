#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x320];
    s32 f320;
} NodeTurretRespawnVars;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x28];
    f32 anim_speed;
    u8 pad4C[0x60];
    NodeTurretRespawnVars *pvars;
} Moby;

extern s32 moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];

extern s32 coll_test_sphere(u128 *, s32, Moby *, u128 *, f32);
extern void node_turret_respawn(Moby *m);
extern void moby_set_anim_frame_pal(void *, s32, f32);
extern void func_00474368(void *, s32, s32);

/* Walks the moby group `group` and respawns each turret, leaving it in state 9 instead when
   `coll_test_sphere` accepts its position, else in state 3 or 1. */
void node_turret_group_respawn(s32 group) {
    u16 *entry;
    Moby *moby;
    NodeTurretRespawnVars *pvars;

    if (group == 0xFF) {
        return;
    }
    entry = moby_group_lists[group];
    while ((group & 0xFF) != 0xFF && group <= moby_group_last_index && entry != 0) {
        if ((s16)entry[-1] < 0 && entry != moby_group_lists[group]) {
            break;
        }
        moby = (Moby *)(moby_array + ((*entry & 0x7FFF) << 8));
        if (moby == NULL) {
            break;
        }
        pvars = moby->pvars;
        if (coll_test_sphere(&moby->f10, 1, NULL, NULL, 0.75f) == 0) {
            node_turret_respawn(moby);
            if (pvars->f320 != 0) {
                func_00474368(moby, 3, -1);
            } else {
                moby_set_anim_frame_pal(moby, 0, 0.0f);
                moby->anim_speed = 1.0f;
                func_00474368(moby, 1, -1);
            }
        } else {
            func_00474368(moby, 9, -1);
        }
        entry++;
    }
}
