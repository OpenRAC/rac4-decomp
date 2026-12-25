#include "common.h"
#include "names/resident_data.h"

extern void func_L00_005E77D0(void *, s32, s32);
extern void func_L00_0066CCE8(void *, s32);
extern s32 func_L00_006A91D0(s32);
extern void func_L00_006EC390(s32 *, void *, s32);
extern s32 func_L41_00411448(void *);
extern s32 func_L41_004114A8(void *);
extern s32 func_L41_004114B8(void *);
extern s32 func_L41_004114C8(void *);
extern void func_L41_004114D8(void *);
extern void func_L41_004115A8(void *, s32, s32);
extern void func_L41_00412DB8(void *);
extern void func_L41_00413000(void *, s32);
extern void func_L41_00413148(void *, s32, s32);
extern void func_L41_0058F9B8(s32, s32, void *, s32);
extern s32 D_00172378_[];
#define D_00172378 (D_00172378_[0])

/* Handles a pickup network event: type 0 initializes the pickup, type 1 applies collection by
   the named player and hides it, type 2 respawns it with a sound. */
void func_L41_00411D70(u8 *pickup, s32 *event) {
    u8 weapon_byte;
    s32 player_uid;
    u8 *pvars;
    u32 type;
    s32 hero;

    type = *event & 0xF;
    pvars = *(u8 **)(pickup + 0xAC);
    switch (type) {
    case 0:
        if ((u32)(pickup[0x20] - 1) < 2) {
            u16 v;
            *(s32 *)(pvars + 0x50) = 0;
            v = *(u16 *)(pickup + 0x34) & 0xEFFF;
            *(u16 *)(pickup + 0x34) = v;
            if (pickup[0x20] == 1) {
                func_L41_00413148(pickup, 0, 0);
            } else {
                *(s32 *)(pickup + 0x98) = 0;
                *(u16 *)(pickup + 0x34) = v | 0x41;
                func_L00_0066CCE8(pickup, 1);
                func_L00_005E77D0(pickup, 4, -1);
            }
            if (func_L41_004114A8(pickup) != 0) {
                func_L00_006EC390(event, &weapon_byte, 1);
                *(s32 *)(pvars + 0xF0) = weapon_byte;
            }
            if (func_L41_00411448(pickup) != 0 || func_L41_004114C8(pickup) != 0 || func_L41_004114A8(pickup) != 0) {
                func_L41_00412DB8(pickup);
            }
        }
        break;
    case 1:
        func_L00_006EC390(event, &player_uid, 4);
        hero = func_L00_006A91D0(player_uid);
        if ((u32)(pickup[0x20] - 4) < 2) {
            func_L41_00413000(pickup, hero);
        }
        *(s32 *)(pickup + 0x98) = 0;
        *(u16 *)(pickup + 0x34) = (*(u16 *)(pickup + 0x34) | 0x41) & 0xEFFF;
        func_L00_0066CCE8(pickup, 1);
        func_L41_004114D8(pickup);
        *(s32 *)(pvars + 0xE4) = level_game_time;
        func_L00_005E77D0(pickup, 6, -1);
        break;
    case 2:
        func_L41_004115A8(pickup, -1, 0);
        func_L41_0058F9B8(0x15, 0, pickup, 0);
        if (func_L41_004114B8(pickup) != 0) {
            func_L41_00412DB8(pickup);
        }
        break;
    }
}
