#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, const char *);
extern const char *text_get(s32);
extern u8 D_0021EE18;
extern s32 is_online_game;
extern s32 D_0021EDD8;
s32 D_0021F840 = 0;
extern u8 *D_0021DDCC;
typedef struct { u8 p[0xB4]; u8 fB4[1]; } Type1;
extern Type1 D_00171D38[];
extern s32 options_menu_page;
extern s32 D_003D93CC[];
s32 D_0021F878[2] = {
    0x14F1, 0x14F0};

/* Sets the On/Off text of the row for the current profile's group and item, flipping the flag
   first when the argument is nonzero. */
void func_004B8788(s32 toggle)
{
    s32 item;
    s32 p;
    s32 player;
    u8 *profile;

    player = gui_context_current();
    if (D_0021EE18 != 0) {
        profile = D_0021DDCC;
    } else {
        profile = *(u8 **)((u8 *)local_hero_get((is_online_game == 0 && D_0021EDD8 == 1) ? (D_0021F840 != 1) : player) + 0x2F00);
    }
    item = profile[0x54C] * 4 + profile[0x558];
    if (toggle) {
        D_00171D38[0].fB4[item] = !D_00171D38[0].fB4[item];
        func_00497980(16);
    }
    p = ui_id_offset(&options_menu_page, D_003D93CC[0]);
    gui_element_set_text(p, text_get(D_0021F878[D_00171D38[0].fB4[item]]));
}
