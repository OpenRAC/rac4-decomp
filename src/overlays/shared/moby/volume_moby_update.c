/* cflags: -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int vu0_q __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 zone;
    u8 id;
    u8 pad9[0x4E - 9];
    u8 inside;
} Ctx;

typedef struct {
    u8 pad0[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    Ctx *ctx;
} Moby;

s32 weather_visible_opening_count = 0;
extern s32 weather_zone_active_frame;
extern s32 current_zone_index[];
extern s32 game_frame_count;
extern s32 weather_zone_active_id;
typedef struct {
    vu0_q pos;
    u8 pad10[0x390 - 0x10];
    u8 path[1];
} Track;

extern Track cameras;
extern s32 volume_moby_init(Moby *, Ctx *);
extern void moby_set_state(void *, s32, s32);
extern void screen_layers_drift_update(vu0_q, void *);
extern void screen_layers_wander_update(void);
extern void screen_layers_update_wave_motion(void);

/* Update of a zone moby: sets it up on first run, then switches between two states as the
   current zone matches its own, keeps `weather_zone_active_id` and `weather_zone_active_frame` up to date and, while inside,
   calls three routines with the camera position. */
void volume_moby_update(Moby *moby)
{
    Ctx *vars = moby->ctx;

    if (moby->mode == 0 && volume_moby_init(moby, vars) == 0) {
        return;
    }
    switch (moby->mode) {
    case 1:
        if (current_zone_index[0] != vars->zone) {
            moby_set_state(moby, 2, -1);
            return;
        }
        weather_zone_active_frame = game_frame_count;
        if (weather_zone_active_id >= 0) {
            weather_zone_active_id = vars->id;
        }
        if (vars->inside == 0 && weather_visible_opening_count == 0) {
            return;
        }
        screen_layers_drift_update(cameras.pos, cameras.path);
        screen_layers_wander_update();
        screen_layers_update_wave_motion();
        return;
    case 2:
        if (current_zone_index[0] == vars->zone) {
            volume_moby_init(moby, vars);
            moby_set_state(moby, 1, -1);
            if (weather_zone_active_id >= 0) {
                weather_zone_active_id = vars->id;
            }
            weather_zone_active_frame = game_frame_count;
        } else if (weather_zone_active_frame != game_frame_count && weather_zone_active_id >= 0) {
            weather_zone_active_id = 0;
        }
        return;
    }
}
