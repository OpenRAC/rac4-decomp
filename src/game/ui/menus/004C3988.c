#include "common.h"
#include "names/game.h"

typedef struct Type1 { s32 f0; s32 f4; } Type1;
extern s32 ui_id_offset(s32 *, s32);
extern s32 func_004C3820(s32);
extern void gui_element_set_color(s32, s32);
extern s32 gui_context_current(void);
extern Type1 D_003D2298[];
extern s32 D_221888;
extern u8 D_30B7F8[];

/* Passes the owner's D_003D2298 entry (via `ui_id_offset`) and func_004C3820's value to `gui_element_set_color`. */
void func_004C3988(void) {
    s32 owner = gui_context_current();
    u8 *root = owner * 0x74 + D_30B7F8;
    gui_element_set_color(ui_id_offset(&D_221888, D_003D2298[*(s32 *)(root + 0x14)].f0), func_004C3820(*(s32 *)(root + 0x14)));
}
