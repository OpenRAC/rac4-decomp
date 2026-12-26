#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x25CC];
    s32 unk25CC;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 unk2E20;
    u8 pad2E24[0x2EE0 - 0x2E24];
    s32 unk2EE0;
    u8 pad2EE4[0x2EF4 - 0x2EE4];
    void *unk2EF4;
    u8 pad2EF8[0x2FEA - 0x2EF8];
    u8 unk2FEA;
} Type1;

extern s32 ui_player_can_use_menu(s32, s32);
extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 hero_vehicle_is_wrecked(void *object);

/* Returns 0 if word 0x2EE0 is set; else 1 only when `ui_player_can_use_menu`(byte 0x2FEA, 1) holds, ui_player_get_weapon_override of that byte is 0, float 0x2E20 is above 0, state 0x25CC is none of ten values, hero_vehicle_is_wrecked is 0 and pointer 0x2EF4 is null. */
s64 hero_can_open_weapon_panel(Type1 *p) {
    s64 result;
    s32 mode;

    if (p->unk2EE0 != 0) {
        return 0;
    }
    result = 0;
    if (ui_player_can_use_menu(p->unk2FEA, 1) && !ui_player_get_weapon_override(p->unk2FEA) && !(p->unk2E20 <= 0.0f)) {
        mode = p->unk25CC;
        if (mode != 0x39 && mode != 0x68 && mode != 0x6A && mode != 0x76 && mode != 0x7A &&
            mode != 0x7B && mode != 0x7E && mode != 0x7F && mode != 0x94 && mode != 0x99 &&
            !hero_vehicle_is_wrecked(p)) {
            s32 t = p->unk2EF4 == 0;
            result = t;
        }
    }
    return result;
}
