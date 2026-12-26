/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern void cheat_menu_change_value(void *, s32);
extern s32 ui_id_offset(void *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(s32, u32);
extern u8 cheat_values[];
extern s32 D_002209DC;
/* Steps the option, skipping value 8, updates its value text and stores the negated value in
   D_002209DC. */
void cheat_menu_change_value_skip_eight(char *p, s32 reverse)
{
    cheat_menu_change_value(p, reverse);
    {
        u8 *current = &cheat_values[*(s32 *)p];
        if (*current == 8) {
            if (!reverse)
                ++*current;
            else
                --*current;
        }
    }
    if (p) {
        s32 id = ui_id_offset(*(char **)(p + 0x70) + 4, 2);
        const char *text = text_get(*(s32 *)(p + (cheat_values[*(s32 *)p] << 2) + 0x1C));
        gui_element_set_text(id, (u32)text);
    }
    D_002209DC = -cheat_values[*(s32 *)p];
}
