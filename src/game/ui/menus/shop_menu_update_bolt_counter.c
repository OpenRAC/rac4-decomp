#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern char shop_menu[];
extern s32 sound_play_by_index(s32, s32, void *);
extern void sound_update(void);
extern s32 player_progress[];
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void ui_play_sound(s32);
/* Plays a queued sound if asked, then eases the displayed bolt count toward the real one and
   writes it as text; when it arrives, stops the counting sound and clears dirty bit 4. */
void shop_menu_update_bolt_counter(void)
{
    char *p = shop_menu;
    if (*(u8 *)(p + 0x13B1)) {
        *(u8 *)(p + 0x13B1) = 0;
        *(s32 *)(p + 0x13AC) = sound_play_by_index(30, 4, 0);
        sound_update();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(p + 0x1388), player_progress[0], 1)) {
        text_format_signed_number(p + 0x1378, *(s32 *)(p + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(p + 0x13B0)) {
            ui_play_sound(32);
            *(u8 *)(p + 0x13B0) = 0;
        }
        *(s32 *)(p + 4) &= ~4;
    }
}
