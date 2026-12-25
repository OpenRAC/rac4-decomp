#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern void func_004A13A0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern char D_0030B358[];

/* Applies four values from the active record and clears its flag. */
void func_004C1068(void)
{
    s32 context = gui_context_current();
    char *menu = D_0030B358 + context * 600;
    f32 x0, x1, x2, x3;
    func_004A13A0(menu + 492, &x0, &x1, &x2, &x3);
    func_0049BFC0(context, 0, 0, x0, x1, x2, x3);
    *(s32 *)(menu + 4) &= ~1;
}
