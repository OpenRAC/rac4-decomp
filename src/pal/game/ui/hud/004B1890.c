#include "pal/menu_context.h"
#include "names/pal/game.h"

extern s32 D_003096C0[];
extern s32 func_005052D0(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);
extern s32 gui_element_get_size(s32 handle, f32 *x, f32 *y);
extern s32 func_005058D8(u32 handle, f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 func_005061B0(u32 handle, s32 x1, s32 y1, s32 x2, s32 y2);

void func_004B1890(void)
{
    f32 coordinates[4];
    f32 x1, y1, x2, y2;
    f32 offset;

    gui_element_get_size(ui_id_offset(&D_L00_002228A8, 3), &coordinates[0], &coordinates[1]);
    offset = (f32)D_003096C0[0] * coordinates[1];
    gui_element_get_position(ui_id_offset(&D_L00_002228A8, 0x22), &coordinates[2], &coordinates[3]);
    func_005052D0(ui_id_offset(&D_L00_002228A8, 0x22), coordinates[2], coordinates[3] + offset);
    func_005061B0(ui_id_offset(&D_L00_002228A8, 2), (s32)&x1, (s32)&y1, (s32)&x2, (s32)&y2);
    func_005058D8(ui_id_offset(&D_L00_002228A8, 2), x1, y1, x2, y2 + offset);
}
