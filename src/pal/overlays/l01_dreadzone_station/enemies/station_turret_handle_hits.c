#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target hit_records[];
extern s32 station_turret_assign_frame;
extern s32 game_frame_count;

extern void station_boss_assign_turrets(void);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 timer_tick_pal(void *);
extern s32 sound_play_class_on_moby_pal(s32, s32, u8 *, s32);
extern void func_00474368(u8 *, s32, s32);
extern s32 rand_below_pal(s32);
extern void moby_set_rgb_pal(u8 *, s32, s32, s32);

/* Runs the turret target assignment once per frame, then applies pending hits to the turret's
   health, flashes it, and sends it to state 4 when health runs out or its owner sets the
   knock-out flag. Always returns 0. */
s32 station_turret_handle_hits(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    s32 flash_frames;

    if (station_turret_assign_frame != game_frame_count) {
        station_boss_assign_turrets();
        station_turret_assign_frame = game_frame_count;
    }
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x800, 0);
    }
    recent_weapons_try_add_level(moby, 7, -1);
    timer_tick_pal(vars + 0x4A0);
    if (hit != NULL && moby[0x20] != 0 && moby[0x20] != 4) {
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x2106) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s32 *)(vars + 0x4A0) == 0) {
            *(f32 *)(vars + 0x280) -= *(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0x4A0) = 5;
            sound_play_class_on_moby_pal(6, 0, moby, 0x2510);
            *(s32 *)(vars + 0x49C) = 0x25;
        }
        if (*(f32 *)(vars + 0x280) < 0.0f) {
            goto die;
        }
    }
    moby[0x2C] = 0xFF;
    timer_tick_pal(vars + 0x49C);
    flash_frames = *(s32 *)(vars + 0x49C);
    if (flash_frames >= 2) {
        *(u16 *)(moby + 0x34) |= 0x200;
        moby[0x23] = rand_below_pal(0x80);
        *(u16 *)(moby + 0x34) |= 0x800;
        moby_set_rgb_pal(moby, 0, 0, 0xFF);
    } else if (flash_frames == 1) {
        moby[0x23] = 0x80;
        *(u16 *)(moby + 0x34) &= ~0xA00;
        moby_set_rgb_pal(moby, vars[0x464], vars[0x465], vars[0x466]);
    }
    if (*(u8 **)(moby + 0xB8) == NULL) {
        return 0;
    }
    if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0xAC) + 0x6A8) == 0 || moby[0x20] == 4 || moby[0x20] == 0) {
        return 0;
    }
die:
    func_00474368(moby, 4, -1);
    return 0;
}
