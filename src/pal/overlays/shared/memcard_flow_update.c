/* PAL version of func_L00_0065B4F8: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *first_player_pad;
extern u8 input_idle_timeout_reached;
extern u8 D_L00_0021DDB4;
s32 input_idle_timeout_countdown = 0;
u8 memcard_flow_finish_pending = 0;
extern void disc_read_update(f32 fparg0);
extern s32 memcard_screen_get_state_level(void);
extern void gui_manager_update_sources_level(void);
extern void gui_update(s32 arg0);
extern s32 ui_player_get_mode(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void ui_player_pop_mode(s32 arg0);
extern void ui_message_box_close(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void sound_update(void);

/* Per-frame update: updates the GUI for each player, counts down 1500 frames since the last
   button press (`input_idle_timeout_reached` is set when it runs out) and, once memcard_screen_get_state_level has returned
   3, waits for player 0 to settle before closing the open slots and setting D_L00_0021DDB4. */
void memcard_flow_update(void) {
    s32 i;
    s32 value;
    s32 slot;

    i = 0;
    gui_manager_update_sources_level();
    if (*hero_count_ptr > 0) {
        do {
            gui_update(i);
            i++;
        } while (i < *hero_count_ptr);
    }
    gui_update(4);
    sound_update();
    disc_read_update(0.0f);
    if (*(s32 *)(first_player_pad + 0x1A0) != 0) {
        input_idle_timeout_countdown = 0x5DC;
    }
    if (--input_idle_timeout_countdown <= 0) {
        input_idle_timeout_countdown = 0;
        input_idle_timeout_reached = 1;
    } else {
        input_idle_timeout_reached = 0;
    }
    if (memcard_screen_get_state_level() == 3) {
        memcard_flow_finish_pending = 1;
    }
    if (memcard_flow_finish_pending != 0) {
        value = ui_player_get_mode(0);
        if (value == func_L00_0061F240(0)) {
            ui_player_pop_mode(0);
            for (slot = 0; slot < 5; slot++) {
                if (func_L00_006268E8(slot) != 0) {
                    ui_message_box_close(slot);
                }
            }
            memcard_flow_finish_pending = 0;
            D_L00_0021DDB4 = 1;
        }
    }
}
