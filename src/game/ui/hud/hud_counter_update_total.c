#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x8];
    char name1[0x10];
    char name2[0x10];
    s32 v28;
    s32 v2C;
    s32 v30;
    s32 v34;
    s32 v38;
    u8 v3C;
    char pad3D[0x13];
} State;

extern State hud_counter_states[];
extern s32 D_00221690;
extern s32 player_progress[];
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_context_current(void);

/* Updates the counter of the current player: shows a change in green or red for 60 frames, then
   rolls it into the displayed total, fading the change text out afterwards. The tracked global
   is probably the bolt count. */
void hud_counter_update_total(void)
{
    State *counter = &hud_counter_states[gui_context_current()];
    s32 total = player_progress[0];
    s32 change = total - counter->v2C;
    s32 n;

    counter->v28 = total;
    if (change != 0) {
        n = counter->v34 + 1;
        counter->v34 = n < 6 ? n : 5;
        gui_element_set_alpha(ui_id_offset(&D_00221690, 4), (f32)counter->v34 / 5.0f);
        if (change != counter->v30 && counter->v3C == 0) {
            counter->v38 = 60;
            counter->v30 = change;
            text_format_signed_number(counter->name2, change, 1);
            gui_element_set_color(ui_id_offset(&D_00221690, 4), counter->v30 > 0 ? 0x8020F0F0 : 0x803050FF);
            return;
        }
        if (counter->v38 != 0) {
            counter->v38--;
            return;
        }
        counter->v30 = change;
        counter->v3C = 1;
        change = math_approach_fraction_int(0.1f, &counter->v30, 0, 1);
        if (change != 0) {
            counter->v2C -= change;
            text_format_signed_number(counter->name2, counter->v30, 1);
            text_format_signed_number(counter->name1, counter->v2C, 0);
        }
    } else if (counter->v34 > 0) {
        counter->v34--;
        gui_element_set_alpha(ui_id_offset(&D_00221690, 4), (f32)counter->v34 / 5.0f);
        counter->v3C = counter->v34 > 0;
    }
}
