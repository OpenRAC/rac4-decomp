/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_006F5670(s32 arg0);
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E3660(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void func_L00_005F4648(void *arg0, s32 arg1);
extern void func_L00_006AD7E0(void *arg0);
extern u8 *match_rules[];
extern s32 match_setup[];
extern s32 is_multiplayer[];
s32 D_002204D0 = 0;

/* Sets a hero's default tuning values and calls its setup method. When `is_multiplayer` is 1 it also
   resets the moby at +0x2EF0 and the related timers. */
void hero_init_defaults(u8 *hero) {
    u8 *methods;
    s32 player_index;
    u8 *moby_flags34;
    u8 *moby_flags36;

    *(f32 *)(hero + 0x1F0) = 1.05f;
    *(f32 *)(hero + 0x1F4) = 0.7f;
    *(f32 *)(hero + 0x1F8) = 1.05f;
    *(f32 *)(hero + 0x1FC) = 0.7f;
    methods = *(u8 **)(hero + 0x14);
    *(f32 *)(hero + 0x204) = 0.45f;
    *(f32 *)(hero + 0x240) = 0.2025f;
    *(s32 *)(hero + 0x24B8) = 0;
    *(s32 *)(hero + 0x25CC) = 0;
    *(s32 *)(hero + 0x644) = 1;
    ((void (*)(u8 *, s32, s32, s32, s32)) *(void **)(methods + 0x3C))(hero, 0, 1, 0, 1);
    *(u8 *)(hero + 0x266C) = 0;
    *(s32 *)(hero + 0x1FE4) = 0x23;
    *(f32 *)(hero + 0x104) = 1.0f;
    *(f32 *)(hero + 0x108) = 1.0f;
    *(f32 *)(hero + 0x25C4) = 1.0f;
    *(f32 *)(hero + 0x1FB0) = 0.75f;
    func_L00_006AD7E0(hero);
    func_L00_005E3660(*(s32 *)(hero + 0x2EF0), (s32 *)(hero + 0x2E88), (s32 *)(hero + 0x2E8C), (s32 *)(hero + 0x2E90));
    if (is_multiplayer[0] == 1) {
        *(s32 *)(hero + 0x2F64) = 0;
        *(s32 *)(hero + 0x2F60) = 0;
        if (match_rules[0][0x32] != 0) {
            if (D_002204D0 == 0) {
                D_002204D0 = (s32) func_L00_005DD000(0x2751, 0x80);
            }
            player_index = *(s32 *)(hero + 0x2F10);
            func_L00_005F4648(*(void **)(hero + 0x2EF0), player_index);
            *(s32 *)(*(u8 **)(hero + 0x2EF0) + 0x60) = func_006F5670(player_index);
            *(u8 *)(match_setup[0] + *(s32 *)(hero + 0x2F10) + 0xFA) = 0;
            *(f32 *)(hero + 0x2F24) = 50.0f;
            *(s32 *)(hero + 0x2F14) = 0;
            (*(u8 **)(hero + 0x2EF0))[0x23] = 0x80;
            moby_flags34 = *(u8 **)(hero + 0x2EF0);
            *(u16 *)(moby_flags34 + 0x34) = (u16) (*(u16 *)(moby_flags34 + 0x34) & 0xDFFF);
            moby_flags36 = *(u8 **)(hero + 0x2EF0);
            *(u16 *)(moby_flags36 + 0x36) = (u16) (*(u16 *)(moby_flags36 + 0x36) & 0xFFF7);
        }
    }
}
