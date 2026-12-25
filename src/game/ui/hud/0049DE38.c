#include "common.h"
#include "names/game.h"

extern u8 D_3070A8[];
extern u8 D_3072A8[];
extern void func_0049B568(void *p, s32 deltas, f32 a, f32 b, f32 c, f32 d);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);

/* Gives a plate a new rectangle, animating it if the plate is visible. */
void func_0049DE38(s32 context, s32 plate_index, f32 x, f32 y, f32 width, f32 height)
{
    s32 saved;
    u8 *plate;
    s32 visible;

    saved = gui_context_current();
    gui_context_select(context);
    if (context == 4) {
        plate = &D_3070A8[plate_index * 0x30];
    } else {
        s32 row = plate_index * 0x30;
        u8 *base = D_3072A8 + (context << 9);
        plate = base + row;
    }
    visible = 0;
    if (plate[0x24] != 0 || *(f32 *)(plate + 0x28) != 0.0f) {
        visible = 1;
    }
    func_0049B568(plate, visible, x, y, width, height);
    gui_context_select(saved);
}
