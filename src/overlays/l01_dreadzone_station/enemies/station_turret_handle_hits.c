#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target hit_records[];
extern s32 station_turret_assign_frame;
extern s32 game_frame_count;

extern void station_boss_assign_turrets(void);
extern void func_005A85F8(u8 *, s32, s32);
extern u8 *func_L00_005E8F08(u8 *, s32, s32);
extern s32 func_L00_005BC980(void *);
extern s32 func_L00_0066D2C8(s32, s32, u8 *, s32);
extern void moby_set_state_level(u8 *, s32, s32);
extern s32 func_L00_005E60A0(s32);
extern void func_L00_005E3648(u8 *, s32, s32, s32);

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
        hit = func_L00_005E8F08(moby, 0x800, 0);
    }
    func_005A85F8(moby, 7, -1);
    func_L00_005BC980(vars + 0x4A0);
    if (hit != NULL && moby[0x20] != 0 && moby[0x20] != 4) {
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x2106) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20AB || *(s16 *)(*(u8 **)(hit + 0x20) + 0xBC) == 0x20E3) {
            *(f32 *)(hit + 0x2C) *= 0.5f;
        }
        if (*(s32 *)(vars + 0x4A0) == 0) {
            *(f32 *)(vars + 0x280) -= *(f32 *)(hit + 0x2C);
            *(s32 *)(vars + 0x4A0) = 6;
            func_L00_0066D2C8(6, 0, moby, 0x2510);
            *(s32 *)(vars + 0x49C) = 0x2D;
        }
        if (*(f32 *)(vars + 0x280) < 0.0f) {
            goto die;
        }
    }
    moby[0x2C] = 0xFF;
    func_L00_005BC980(vars + 0x49C);
    flash_frames = *(s32 *)(vars + 0x49C);
    if (flash_frames >= 2) {
        *(u16 *)(moby + 0x34) |= 0x200;
        moby[0x23] = func_L00_005E60A0(0x80);
        *(u16 *)(moby + 0x34) |= 0x800;
        func_L00_005E3648(moby, 0, 0, 0xFF);
    } else if (flash_frames == 1) {
        moby[0x23] = 0x80;
        *(u16 *)(moby + 0x34) &= ~0xA00;
        func_L00_005E3648(moby, vars[0x464], vars[0x465], vars[0x466]);
    }
    if (*(u8 **)(moby + 0xB8) == NULL) {
        return 0;
    }
    if (*(s32 *)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0xAC) + 0x6A8) == 0 || moby[0x20] == 4 || moby[0x20] == 0) {
        return 0;
    }
die:
    moby_set_state_level(moby, 4, -1);
    return 0;
}
