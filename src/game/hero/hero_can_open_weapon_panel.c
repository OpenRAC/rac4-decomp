#include "common.h"
#include "names/game.h"

extern s32 ui_player_can_use_menu(s32 playerIndex, u32 previousState);
extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 hero_vehicle_is_wrecked(void *object);

/* Returns 1 when the hero's lock, health and state checks all pass and it has no vehicle, else
   0. */
s64 hero_can_open_weapon_panel(u8 *hero) {
    s64 r;
    s32 v;
    s32 state;

    if (*(s32 *)(hero + 0x2EE0) != 0)
        return 0;
    r = 0;
    if (ui_player_can_use_menu(*(u8 *)(hero + 0x2FEA), 1) != 0) {
        if (ui_player_get_weapon_override(*(u8 *)(hero + 0x2FEA)) == 0) {
            if (!(*(f32 *)(hero + 0x2E20) <= 0.0f)) {
                state = *(s32 *)(hero + 0x25CC);
                if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 ||
                    state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                    state == 0x94)
                    goto done;
                if (state == 0x99)
                    goto done;
                if (hero_vehicle_is_wrecked(hero) != 0)
                    goto done;
                v = !*(u32 *)(hero + 0x2EF4); r = v;
            }
        }
    }
done:
    return r;
}
