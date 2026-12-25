#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 func_00497848(u32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern u8 D_0021FAA8[];
extern s32 D_221940;
extern u8 D_30EC90[];

/* Creates the widget group of the current player's tip list and fills its title and prompt
   texts. */
// Sets up the group at D_221940 for the current index, then registers the two resource handles.
void func_004CE2F8(void)
{
    u8 *grp;
    u8 *aux;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s0_2;

    temp_s0 = gui_context_current();
    func_00501638(&D_221940, 0x1D, -1);
    func_00505B70(0xF, D_221940);
    func_00501730(&D_221940, -1, (f32) func_00497848(temp_s0));
    grp = D_30EC90;
    aux = D_0021FAA8;
    temp_s2 = text_get(0x234F);
    libc_sprintf((s8 *) grp, (s8 *) aux, temp_s2, text_get(0x2350));
    gui_element_set_text(ui_id_offset(&D_221940, 0xB), (u32) grp);
    temp_s0_2 = ui_id_offset(&D_221940, 0xC);
    gui_element_set_text(temp_s0_2, text_get(0x235F));
}
