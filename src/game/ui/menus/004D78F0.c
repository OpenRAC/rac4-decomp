#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);
extern void func_004A13A0(void *, f32 *, f32 *, f32 *, f32 *);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern void func_0049C248(s32, s32);
extern char D_0031E898[];
u8 D_0021FC10 = 0;

/* Moves the highlight box to the selected row, or hides it when no row was chosen, and clears
   dirty bit 2. */
void func_004D78F0(void)
{
    f32 a, b, c, d;
    s32 player = gui_context_current();
    char *page = D_0031E898 + player * 0x528;
    if (D_0021FC10) {
        func_004A13A0(page + 0x4BC, &a, &b, &c, &d);
        func_0049BFC0(player, 0, 0, a, b, c, d);
    } else {
        func_0049C248(player, 0);
    }
    *(s32 *)(page + 4) &= ~2;
}
