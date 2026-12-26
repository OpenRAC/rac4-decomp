#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void interact_prompt_object_use(u8 *, s32, u8 *);
extern void ui_ranked_list_set_priority_forward(u8 *, s32, s32);
extern s32 func_L00_005A00F8(void);
extern void moby_delete(void *);
extern s32 prompt_claim(s32, s32, s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 game_state, game_frame_count;
s32 D_0021E814 = 0, multiplayer_match_mode = 0, coop_campaign_active = 0;
extern u8 player_prompt_slots[];
extern u8 *hero_pointers[];
typedef struct { u8 pad[0x4C]; s32 (*get_view_index)(u8 *); } HeroMethods;

/* Update of an object a hero can use: once a hero stands on or at it and is in a usable state,
   claims prompt 0x856 and, on button 0x10, calls `interact_prompt_object_use`. Deletes itself at start in
   some game modes. */
void interact_prompt_object_update(u8 *moby) {
    s32 i, id, type, seen;
    u8 *hero, *near_hero;
    if (func_L00_005A00F8() != 0 || game_state == 2 || D_0021E814 == 2) return;
    if (moby[0x20] != 0)
        ui_ranked_list_set_priority_forward(moby, 14, -1);
    switch (moby[0x20]) {
    case 0:
        if ((multiplayer_match_mode == 0 && coop_campaign_active == 1) || multiplayer_match_mode == 1) {
            moby_delete(moby);
            return;
        }
        moby[0x30] = 0xFF;
        *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            for (i = 0, near_hero = hero_pointers[0]; i < 10; i++, near_hero = hero_pointers[i]) {
                if (near_hero != 0 && *(u8 **)(near_hero + 0x2EC) == moby)
                    moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 2: {
        s32 c0, c1, c2;
        f32 zero;
        seen = 0;
        i = 0;
        hero = hero_pointers[0];
        zero = 0.0f;
        c0 = 0x39; c1 = 0x68; c2 = 0x6A;
        for (; i < 10; i++, hero = hero_pointers[i]) {
            if (hero == 0 || *(f32 *)(hero + 0x2E20) <= zero) continue;
            type = *(s32 *)(hero + 0x25CC);
            if (type == c0 || type == c1 || type == c2 || type == 0x76 ||
                type == 0x7A || type == 0x7B || type == 0x7E || type == 0x7F ||
                type == 0x94 || type == 0x99) continue;
            if (hero_vehicle_is_wrecked(hero) != 0 || *(u8 **)(hero + 0x2EC) != moby) continue;
            seen = 1;
            prompt_claim((*(HeroMethods **)(hero + 0x14))->get_view_index(hero), 15, 0x856);
            id = (*(HeroMethods **)(hero + 0x14))->get_view_index(hero);
            if (*(s32 *)(player_prompt_slots + id * 0x1C) != 15) continue;
            if (*(s32 *)(*(u8 **)(hero + 0x2F00) + 0x1A4) & 0x10) {
                interact_prompt_object_use(moby, i, hero);
                moby_set_state(moby, 1, -1);
            }
        }
        if (!seen) moby_set_state(moby, 1, -1);
        break;
    }
    }
    ++*(u16 *)(moby + 0x6A);
}