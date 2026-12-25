#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern void func_0049C158(s32, s32, s32, s32);
typedef struct Type1 {
    char pad[0x14];
    s32 f14;
    char pad18[8];
} Type1;
extern Type1 D_003D2618[];
extern s32 save_select_gui;

/* Apply the selected record's handle to the current slot. */
void func_004CAEC8(s32 index)
{
    s32 slot = gui_context_current();
    s32 handle = ui_id_offset(&save_select_gui, D_003D2618[index].f14);
    func_0049C158(slot, 0, handle, 0);
}
