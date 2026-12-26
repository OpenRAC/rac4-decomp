#include "common.h"
#include "names/levels.h"

extern void func_L00_005C97D8();
extern void func_L00_006AC9F0(void *, f32);
extern void func_L00_006CBB48(void *, s32, s32, s32);
extern void func_L00_006FF698(s32, s32, s32);
extern u8 *func_L00_00700690(s32, s32);
extern void pickup_start_collected_state(s32, void *);
extern s32 pickup_gives_weapon();
extern s32 pickup_is_variable_weapon(void *);
extern s32 pickup_is_health(void *);
extern s32 func_L41_004114C8(void *);

/* Gives the pickup's contents to a live hero: a weapon with its ammo, or full health. Returns 1
   when the hero is alive and able to take it. */
s32 pickup_give_to_hero(void *pickup, void *hero) {
    u8 *pvars;
    u8 *weapon_def;
    s32 h;

    pvars = *(u8 **)((u8 *)pickup + 0xAC);
    if (hero != 0 && *(f32 *)((u8 *)hero + 0x2E20) > 0.0f) {
    if (*(s32 *)((u8 *)hero + 0x25D4) == 0x14) {
        return 0;
    }
    if (pickup_gives_weapon() != 0) {
        func_L00_006CBB48(hero, *(s32 *)(pvars + 0xEC), 0, -1);
        weapon_def = func_L00_00700690(*(s32 *)(pvars + 0xEC), 0);
        func_L00_006FF698(*(s32 *)((u8 *)hero + 0x26E4), *(s32 *)(pvars + 0xEC), *(s16 *)(weapon_def + 0x42));
    } else if (pickup_is_variable_weapon(pickup) != 0) {
        func_L00_006CBB48(hero, *(s32 *)(pvars + 0xF0), 0, -1);
        weapon_def = func_L00_00700690(*(s32 *)(pvars + 0xF0), 0);
        func_L00_006FF698(*(s32 *)((u8 *)hero + 0x26E4), *(s32 *)(pvars + 0xF0), *(s16 *)(weapon_def + 0x42));
    } else if (pickup_is_health(pickup) != 0) {
        h = *(s32 *)(pvars + 0xE8);
        if (h != 0) {
            pickup_start_collected_state(h, hero);
            *(s32 *)(pvars + 0xE8) = 0;
        }
        func_L00_006AC9F0(hero, *(f32 *)((u8 *)hero + 0x2F24));
        if (*(u8 *)((u8 *)hero + 0x266D) != 0) {
            func_L00_005C97D8(0x2995, 0x30C, 2);
        }
    } else {
        func_L41_004114C8(pickup);
    }
    return 1;
    }
    return 0;
}
