#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
s32 D_0021F940 = 12059;
s32 D_0021F950 = 12643;
extern s32 D_003D9500[][13];
extern const char *func_0045E850(s32);
extern s32 func_005062D0(u32, const char *);
/* Sets the page title, the 13 labels of the selected layout and the footer text. */
s32 func_004BA330(void)
{
    s32 player = gui_context_current();
    MenuContext *record = menu_context(player);
    u32 element = ui_id_offset(&controls_page, 100);
    s32 i;
    func_005062D0(element, func_0045E850(*(s32 *)((u32)&D_0021F940 + (u32)record->selection * 4)));
    for (i = 0; i < 13; i++) {
        element = ui_id_offset(&controls_page, i + 180);
        func_005062D0(element, func_0045E850(D_003D9500[record->selection][i]));
    }
    element = ui_id_offset(&controls_page, 182);
    return func_005062D0(element, func_0045E850(*(s32 *)((u32)&D_0021F950 + (u32)record->displayMode * 4)));
}
