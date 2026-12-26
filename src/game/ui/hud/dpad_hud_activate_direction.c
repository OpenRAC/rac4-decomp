/* cflags: -O2 -G16 -fopt-stack -mno-check-zero-division -ffunction-sections */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* The existing word grid and the independently observed word at +0x58. */
typedef struct {
    u8 bytes_00[0x18];
    s32 value[4][4];
    s32 word_58;
    u8 bytes_5c[8];
} HudRecord;
typedef char HudRecordSizeCheck[(sizeof(HudRecord) == 0x64) ? 1 : -1];
typedef char HudRecordAlignmentCheck[(__alignof__(HudRecord) == 4) ? 1 : -1];
extern HudRecord dpad_hud_states[];

typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
extern Entry dpad_commands[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 dpad_hud_update_mask = 0;
extern s32 gui_context_current(void);
s32 D_0021F728[4] = {13, 12, 11, 16};
typedef int Quad __attribute__((mode(TI)));
typedef struct Player {
    u8 pad[0xA0];
    Quad position;
} Player;
extern Player *D_0021EDB8;
extern s32 dpad_hud_widgets;
f32 dpad_hud_popup_timer = 0.0f;

extern void squad_notice_add_for_moby(u8 *, s32);
/* The caller passes the full position in a0. The callee ignores it. */
extern void squad_notice_add(Quad, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 squad_notice_get_text(u32);
extern s32 gui_element_set_text(s32, u32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 ui_player_can_equip_weapon(s32, s32);
extern void dpad_hud_request_redraw(void);
extern void quick_select_request_split_redraw(void);
extern s32 ui_player_try_equip_weapon(s32, s32);

/* Activate one of the four HUD rows for the current player. */
void dpad_hud_activate_direction(s32 row)
{
    s32 player = gui_context_current();
    HudRecord *hud = &dpad_hud_states[player];

    if (!is_online_game && !D_0021EDD8) {
        s32 handle;

        if (dpad_commands[row].b)
            squad_notice_add_for_moby((u8 *)dpad_commands[row].b, 0);
        else
            squad_notice_add(D_0021EDB8->position, dpad_commands[row].a, 0);
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        dpad_hud_popup_timer = 4.0f;
        dpad_hud_update_mask |= 8;
        gui_element_set_alpha(ui_id_offset(&dpad_hud_widgets, 100), 1.0f);
        handle = ui_id_offset(&dpad_hud_widgets, 100);
        gui_element_set_text(handle, squad_notice_get_text(dpad_commands[row].a));
        gui_element_set_position(ui_id_offset(&dpad_hud_widgets, 100), 0.128f, 0.7f);
    } else if (ui_player_can_equip_weapon(player, D_0021F728[row])) {
        dpad_hud_request_redraw();
        quick_select_request_split_redraw();
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        ui_player_try_equip_weapon(player, D_0021F728[row]);
    }
}
