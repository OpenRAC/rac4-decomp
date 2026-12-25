#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x68];
    f32 f68;
    u8 pad6C[0xB8 - 0x6C];
} Player_4A8CB8;

extern s32 is_online_game;
extern u32 D_0021EDD8;
extern s32 D_00221650;
extern u8 quick_select[];
extern s32 gui_context_current(void);
extern s32 func_004A86E0(void);
extern s32 ui_id_offset(s32 *, s32);
extern s32 func_00498270(s32, s32, s64, s32, s32);
extern s32 func_00496B88(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_text(s32, s32);

static inline s32 func_004A8CB8_low(void) {
    return D_0021EDD8 < 2;
}

/* Updates the quick select weapon name for the highlighted entry, hiding it when nothing is
   highlighted. */
void func_004A8CB8(void) {
    s32 player = gui_context_current();
    s32 weapon = func_004A86E0();

    if (weapon) {
        s32 c;
        s64 flag;
        gui_element_set_visible(ui_id_offset(&D_00221650, 0x2F), 1);
        c = ui_id_offset(&D_00221650, 0x2F);
        flag = 0;
        if (is_online_game == 0) {
            flag = func_004A8CB8_low();
        }
        gui_element_set_text(c, func_00498270(player, weapon, flag, 0, 1));
        if (func_00496B88(player) == 4) {
            ((Player_4A8CB8 *)(player * 0xB8 + (s32)quick_select))->f68 = 5.0f;
        }
    } else {
        gui_element_set_visible(ui_id_offset(&D_00221650, 0x2F), 0);
    }
}
