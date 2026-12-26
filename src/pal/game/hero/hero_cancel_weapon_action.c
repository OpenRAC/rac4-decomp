#include "common.h"
#include "names/pal/game.h"

extern void moby_fade_out_anim_layer(void *, void *, s32);
extern void moby_set_anim(void *, s32, s32, f32);
extern s32 hero_get_weapon_anim(void *, s32);
extern void hero_set_anim(void *, s32, s32, s32, f32);

// Clear the two handles at arg0+0x7E8 and the flags at 0x2658/0x265A, then call `hero_set_anim` when 0x25CC is 0 and the owner's byte 0x54 matches 0x2DD4.
void hero_cancel_weapon_action(u8 *arg0) {
    s32 i;

    *(s32 *)(arg0 + 0x7F4) = 0;
    if (arg0[0x265A] == 0) {
        arg0[0x265A] = 0;
        arg0[0x2658] = 0;
        for (i = 0; i < 2; i++) {
            void **slot = (void **)(arg0 + 0x7E8) + i;
            if (*slot != 0) {
                moby_fade_out_anim_layer(*(void **)(arg0 + 0x2EF0), *slot, 0);
                *slot = 0;
            }
        }
        if (*(s32 *)(arg0 + 0x25CC) == 0 &&
            (*(u8 **)(arg0 + 0x2EF0))[0x54] == *(s32 *)(arg0 + 0x2DD4)) {
            if (*(s32 *)(arg0 + 0x2318) == 3) {
                hero_set_anim(arg0, 0x3E, 0, 0, -2.0f);
                moby_set_anim(*(void **)(arg0 + 0x22F0), 4, -2, 0.0f);
            } else {
                hero_set_anim(arg0, hero_get_weapon_anim(arg0, 0), 0, 0, -2.0f);
            }
        }
    } else {
        arg0[0x265A] = 0;
        arg0[0x2658] = 0;
        if (*(s32 *)(arg0 + 0x7E8) != 0) {
            for (i = 0; i < 2; i++) {
                void **slot = (void **)(arg0 + 0x7E8) + i;
                if (*slot != 0) {
                    moby_fade_out_anim_layer(*(void **)(arg0 + 0x2EF0), *slot, 8);
                    *slot = 0;
                }
            }
            *(s32 *)(arg0 + 0x7F4) = 0;
        }
        if (*(s32 *)(arg0 + 0x25CC) == 0 &&
            (*(u8 **)(arg0 + 0x2EF0))[0x54] == *(s32 *)(arg0 + 0x2DD4)) {
            if (*(s32 *)(arg0 + 0x2318) == 3) {
                hero_set_anim(arg0, 0x3E, 0, 0, -2.0f);
            } else {
                hero_set_anim(arg0, hero_get_weapon_anim(arg0, 0), 0, 0, -2.0f);
            }
        }
        arg0[0x265A] = 0;
        arg0[0x2658] = 0;
    }
}
