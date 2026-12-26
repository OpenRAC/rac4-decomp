#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct T2 { char _p0[0x60C]; s16 shots_fired; } T2;
typedef struct T1 { char _p0[0xAC]; T2 *pvars; } T1;

extern void turret_fire_narrow_shot(void *);
extern void moby_stop_action(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_start_action(void *, s32, s32, s32, s32, s32, f32);

/* Action handler: each event 2 fires a narrow shot and counts it, stopping the action after 3
   shots; event 4 starts state 0x12 and action 3. */
s32 turret_burst_fire_action(T1 *moby, s32 event) {
    T2 *pvars = moby->pvars;
    switch (event) {
    case 2:
        turret_fire_narrow_shot(moby);
        pvars->shots_fired++;
        if (pvars->shots_fired >= 3) {
            moby_stop_action(moby, 0xC, 0);
        }
        break;
    case 3:
        break;
    case 4:
        moby_set_state(moby, 0x12, -1);
        moby_start_action(moby, 3, 0, 0, 0, 0, 0.0f);
        break;
    }
    return 1;
}
