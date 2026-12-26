#include "common.h"
#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    f32 f4;
    f32 f8;
    s32 fC;
} Type1;

extern void moby_set_state(void *o, u8 state, s32 type);
extern s32 area_contains_point(Quadword position, s32 index);
extern void camera_follow_override_distance_ntsc(s32 index, s32 copy_to_alt, f32 value, f32 rate);
extern void camera_follow_override_tilt(s32 index, f32 value);
extern void camera_follow_override_height_ntsc(s32 index, f32 value, f32 rate);
extern void func_L01_0051FA98(s32 player, s32 axes);

/* State 0 sets +0x30 to 0xFF and moves to state 1; state 1 then, for each player inside the region
 * cfg->f0, sets the player's timed values from cfg (f8 converted from degrees) and the axes mode
 * chosen by cfg->fC. */
void camera_override_volume_update(u8 *moby) {
    Type1 *cfg = *(Type1 **)(moby + 0xAC);
    s32 i;
    u8 *pl;

    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        moby_set_state(moby, 1, -1);
    case 1:
        for (i = 0, pl = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; pl = hero_pointers[++i]) {
            if (pl != 0 && cfg->f0 != -1 && area_contains_point(*(Quadword *)(pl + 0xA0), cfg->f0) != 0) {
                camera_follow_override_distance_ntsc(*(s32 *)(pl + 0x2F10), 0, cfg->f4, 0.003f);
                camera_follow_override_tilt(*(s32 *)(pl + 0x2F10), cfg->f8 * 0.017453292f);
                camera_follow_override_height_ntsc(*(s32 *)(pl + 0x2F10), 2.0f, 0.003f);
                if (cfg->fC != -1) {
                    if (cfg->fC == 1) {
                        func_L01_0051FA98(*(s32 *)(pl + 0x2F10), -1);
                    } else if (cfg->fC == 2) {
                        func_L01_0051FA98(*(s32 *)(pl + 0x2F10), 1);
                    } else if (cfg->fC == 3) {
                        func_L01_0051FA98(*(s32 *)(pl + 0x2F10), 2);
                    }
                }
            }
        }
        break;
    }
}
