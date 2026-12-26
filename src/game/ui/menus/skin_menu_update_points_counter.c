#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char skin_menu[];
extern s32 sound_play_by_index(s32, s32, void *);
extern void sound_update(void);
extern s32 mission_points_unspent(void);
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void ui_play_sound(s32);
/* Plays a queued sound if asked, then eases the displayed points toward the unspent points and
   rewrites the counter text until it arrives. */
void skin_menu_update_points_counter(void)
{
    char *screen = skin_menu;
    if (*(u8 *)(screen + 0x13BD)) {
        *(u8 *)(screen + 0x13BD) = 0;
        sound_play_by_index(30, 4, 0);
        sound_update();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(screen + 0x1388), mission_points_unspent(), 1)) {
        text_format_signed_number(screen + 0x1378, *(s32 *)(screen + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(screen + 0x13BC)) {
            ui_play_sound(32);
            *(u8 *)(screen + 0x13BC) = 0;
        }
        *(s32 *)(screen + 4) &= ~4;
    }
}
