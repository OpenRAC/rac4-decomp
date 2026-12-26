#include "common.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x798];
    s32 f798;
} StationObjectData;

extern s32 moby_motion_set_turn_rates(u8 *obj, f32 x, f32 y, f32 z);
extern s32 station_boss_get_stage_state_pal(u8 *obj);
extern void station_boss_enter_state(u8 *obj, s32 state, s32 mode, s32 arg3);

void station_boss_enter_pending_stage_state(u8 *obj) {
    StationObjectData *data;
    s32 state;
    f32 step;

    data = (StationObjectData *)((PalObject *)obj)->data;
    step = 0.011170108f;
    moby_motion_set_turn_rates(obj, step, step, 0.50265485f);
    state = data->f798;
    if (state > 0) {
        station_boss_enter_state(obj, state, -1, 0);
        return;
    }
    station_boss_enter_state(obj, station_boss_get_stage_state_pal(obj), -1, 0);
}
