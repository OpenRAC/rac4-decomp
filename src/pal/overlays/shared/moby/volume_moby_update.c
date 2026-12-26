#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj Obj;

typedef struct State {
    u8 pad0[4];
    s32 f4;
    u8 f8;
    u8 pad9[0x4E - 9];
    u8 f4E;
} State;

struct Obj {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    State *fAC;
};

typedef struct Slot {
    u128 f0;
    u8 pad10[0x390 - 0x10];
    u8 f390[0x470 - 0x390];
} Slot;

s32 weather_visible_opening_count = 0;
extern s32 weather_zone_active_frame;
extern s32 game_frame_count;
extern s32 weather_zone_active_id;
extern s32 current_zone_index[];
extern Slot cameras[];

extern s32 volume_moby_init(Obj *object, State *state);
extern void moby_set_state(Obj *object, u8 state, s32 type);
extern void screen_layers_drift_update(u128 a, u8 *b);
extern void screen_layers_wander_update(void);
extern void screen_layers_update_wave_motion(void);

/* State 1: if `current_zone_index`[0] equals f4, stores `game_frame_count` and f8, then calls the L00 helpers on slot 0 when f4E or `weather_visible_opening_count` is set; else sets state 2. State 2 sets state 1 on a match. */
void volume_moby_update(Obj *object) {
    State *state = object->fAC;

    if (object->f20 == 0 && volume_moby_init(object, state) == 0) {
        return;
    }
    switch (object->f20) {
    case 1:
        if (current_zone_index[0] != state->f4) {
            moby_set_state(object, 2, -1);
            return;
        }
        weather_zone_active_frame = game_frame_count;
        if (weather_zone_active_id >= 0) {
            weather_zone_active_id = state->f8;
        }
        if (state->f4E == 0 && weather_visible_opening_count == 0) {
            return;
        }
        screen_layers_drift_update(cameras[0].f0, cameras[0].f390);
        screen_layers_wander_update();
        screen_layers_update_wave_motion();
        break;
    case 2:
        if (current_zone_index[0] == state->f4) {
            volume_moby_init(object, state);
            moby_set_state(object, 1, -1);
            if (weather_zone_active_id >= 0) {
                weather_zone_active_id = state->f8;
            }
            weather_zone_active_frame = game_frame_count;
        } else if (weather_zone_active_frame != game_frame_count && weather_zone_active_id >= 0) {
            weather_zone_active_id = 0;
        }
        break;
    }
}
