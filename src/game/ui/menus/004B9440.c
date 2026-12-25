#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 D_002217B8;
extern s32 controls_page;
s32 D_0021F8A0 = 12059;
s32 D_0021F8B0 = 12643;
extern s32 D_003D9488[][13];
extern s32 gui_context_current(void);
extern u32 ui_id_offset(const s32 *, s32);
extern const char *text_get(s32);
extern s32 gui_element_set_text(u32, const char *);
/* Sets the page title, the 13 labels of the selected layout and the footer text. */
s32 func_004B9440(void)
{
    s32 player = gui_context_current();
    s32 *record = (s32 *)((u32)&D_002217B8 + ((u32)player << 4));
    u32 element = ui_id_offset(&controls_page, 100);
    s32 i;
    gui_element_set_text(element, text_get(*(s32 *)((u32)&D_0021F8A0 + (u32)record[1] * 4)));
    for (i = 0; i < 13; i++) {
        element = ui_id_offset(&controls_page, i + 180);
        gui_element_set_text(element, text_get(D_003D9488[record[1]][i]));
    }
    element = ui_id_offset(&controls_page, 182);
    return gui_element_set_text(element, text_get(*(s32 *)((u32)&D_0021F8B0 + (u32)record[2] * 4)));
}
