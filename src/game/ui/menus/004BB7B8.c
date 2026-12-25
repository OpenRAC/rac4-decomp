#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_004BB958(void);
extern s32 gui_context_current(void);
extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern s32 func_0054AB78(s32 arg0);
extern void func_004BB920(s32);
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 challenge_menu_level;
extern u8 D_0030A6F0[];

/* Validates the current player's selected entry and shows a message dialog. */
void func_004BB7B8(void)
{
    s32 player;
    u8 *list;
    u8 *entry;
    u8 *item;
    s32 selected;
    s32 differs;
    s32 text_id;
    s32 record;

    player = gui_context_current();
    list = D_0030A6F0 + player * 0x534;
    list += 0x4C8;
    if (*(s32 *)(list + 0x50) > 0) {
        selected = *(s32 *)(list + 0x54);
        entry = 0;
        if (selected >= 0) {
            entry = *(u8 **)(list + 0x34) + selected * 0x18;
        }
        item = *(u8 **)(entry + 8);
        if (*item == 0) {
            record = func_0054AB78(challenge_menu_level);
            record = func_0054AB08(record, *(s32 *)(item + 4));
            entry = func_0054A998(record);
            differs = current_challenge_index != *(s32 *)(item + 4);
            if (func_0054AB78(*(s32 *)entry) != current_level % 20) {
                func_00497980(7);
                text_id = 0x3056;
            } else if (differs) {
                if (current_challenge_index == -1) {
                    func_004BB958();
                    return;
                }
                func_00497980(7);
                text_id = 0x3057;
            } else {
                func_00497980(7);
                text_id = 0x305B;
            }
            func_0049E790(player, (const char *)text_get(text_id), func_004BB920, 3, 0, 0, 0, -1.0f);
        } else {
            func_00497980(4);
        }
    }
}
