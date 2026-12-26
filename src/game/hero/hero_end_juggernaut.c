#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void voice_set_team_channel(s32);
extern void weapon_set_level(s32, s32, s32);
extern s32 weapon_is_owned(s32, s32);
extern s32 alpha_mod_uninstall(s32, s32, s32, s32);
extern s32 alpha_mods_remove_all(s32, s32, s32);
extern s32 match_setup;

/* Ends a hero mode: when the value at 0x2F14 is 1, clears items 1 to 19 of the player, then
   resets that value, the moby's flags and opacity and sets 50.0 at 0x2F24. */
void hero_end_juggernaut(u8 *hero) {
    s32 i;
    s32 n;
    u8 *sub;

    if (*(s32 *)(hero + 0x2F14) == 1) {
        i = 1;
        do {
            s32 next;
            n = 10;
            next = i + 1;
            while (--n != -1) {
                if (alpha_mod_uninstall(*(s32 *)(hero + 0x26E4), i, 2, 0) == 0) {
                    break;
                }
            }
            alpha_mods_remove_all(*(s32 *)(hero + 0x26E4), i, 0);
            i = next;
        } while (i < 20);
        for (n = 2; n < 20; n++) {
            if (weapon_is_owned(*(s32 *)(hero + 0x26E4), n) & 0xFF) {
                weapon_set_level(*(s32 *)(hero + 0x26E4), n, 0);
            }
        }
    }
    *(u8 *)(match_setup + *(s32 *)(hero + 0x2F10) + 0xFA) = 0;
    *(s32 *)(hero + 0x2F14) = 0;
    (*(u8 **)(hero + 0x2EF0))[0xBE] |= 0x10;
    (*(u8 **)(hero + 0x2EF0))[0xBE] &= 0xF7;
    *(u16 *)(hero + 0x1FCA) = *(s32 *)(hero + 0x2F14);
    sub = *(u8 **)(hero + 0x2F28);
    if (sub != 0) {
        u8 *inner = *(u8 **)(sub + 4);
        if (inner != 0) {
            *(s32 *)(inner + 0x40) = *(s32 *)(hero + 0x2F14);
        }
    }
    *(f32 *)(hero + 0x2F24) = 50.0f;
    if (hero[0x266D] != 0) {
        voice_set_team_channel(1);
    }
    (*(u8 **)(hero + 0x2EF0))[0x23] = 0x80;
    *(u16 *)(*(u8 **)(hero + 0x2EF0) + 0x34) &= 0xDFFF;
    *(u16 *)(*(u8 **)(hero + 0x2EF0) + 0x36) &= 0xFFF7;
}
