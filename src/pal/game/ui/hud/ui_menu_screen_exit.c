#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 ui_menu_states_short[];
extern s16 D_001F36AC[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 D_0021EE4C;
extern s32 D_002216A4;
extern void (*ui_menu_page_handlers[])(s32 arg0);

s32 gui_context_current_pal(void);
void ui_player_apply_pending_mode(s32 arg0);

void ui_menu_screen_exit(void)
{
    s32 index;
    s32 object;
    s32 count;
    s32 entry;
    void (*callback)(s32 arg0);

    index = gui_context_current_pal();
    object = (s32)(ui_menu_states_short + index * 0x3C);
    D_001F36AC[0] = 0;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        D_0021EE4C = D_002216A4;
    }
    count = *(s32 *)(object + 0xC);
    if (count > 0) {
        do {
            count--;
            *(s32 *)(object + 0xC) = count;
            entry = (s32)ui_menu_page_handlers + (count << 4);
            callback = *(void (**)(s32 arg0))(entry + 4);
            if (callback != 0) {
                callback(index);
            }
            count = *(s32 *)(object + 0xC);
        } while (count > 0);
    }
    ui_player_apply_pending_mode(index);
}
