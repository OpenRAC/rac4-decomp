#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern void func_004A13A0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern char D_0030A6F0[];

/* Reads the list's rectangle, passes it to func_0049BFC0 and clears redraw flag 4. */
void func_004BBAE8(void)
{
    f32 x0, y0, x1, y1;
    s32 player = gui_context_current();
    char *menu = D_0030A6F0 + player * 0x534;
    func_004A13A0(menu + 0x4C8, &x0, &y0, &x1, &y1);
    func_0049BFC0(player, 0, 0, x0, y0, x1, y1);
    *(s32 *)(menu + 4) &= ~4;
}
