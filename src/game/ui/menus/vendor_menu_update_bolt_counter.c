#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern char vendor_menu[];
extern s32 sound_play_by_index(s32, s32, void *);
extern void sound_update(void);
extern s32 player_progress[];
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void ui_play_sound(s32);
/* Moves the shown bolt count toward `player_progress`; a looping sound starts when requested and stops
   once the count arrives, after which flag bit 2 is cleared. */
void vendor_menu_update_bolt_counter(void)
{
    char *menu = vendor_menu;
    if (*(u8 *)(menu + 0x13A9)) {
        *(u8 *)(menu + 0x13A9) = 0;
        *(s32 *)(menu + 0x13A4) = sound_play_by_index(30, 4, 0);
        sound_update();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(menu + 0x1388), player_progress[0], 1)) {
        text_format_signed_number(menu + 0x1378, *(s32 *)(menu + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(menu + 0x13A8)) {
            ui_play_sound(32);
        }
        *(s32 *)(menu + 4) &= ~4;
    }
}
