#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void func_004A13A0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern char picture_list_screens[];
/* Refresh the current entry rectangle and clear its pending bit. */
void func_004D1CF8(void)
{
    f32 a, b, c, d;
    s32 i = gui_context_current();
    char *p = picture_list_screens + i * 0x15c;
    func_004A13A0(p + 0xf0, &a, &b, &c, &d);
    func_0049BFC0(i, 0, 0, a, b, c, d);
    *(s32 *)(p + 8) &= ~4;
}
