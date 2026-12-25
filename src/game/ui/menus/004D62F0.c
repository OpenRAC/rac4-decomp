#include "common.h"
#include "names/game.h"

extern int gui_context_current(void);
extern char D_0031D100[];
extern void func_004A13A0(void *, float *, float *, float *, float *);
extern void func_0049BFC0(int, int, int, float, float, float, float);
/* Moves the highlight box to the selected row of the current player's results list and clears
   dirty bit 2. */
void func_004D62F0(void)
{
    float a, b, c, d;
    int player = gui_context_current();
    char *page = D_0031D100 + player * 0x528;
    func_004A13A0(page + 0x4BC, &a, &b, &c, &d);
    func_0049BFC0(player, 0, 0, a, b, c, d);
    *(int *)(page + 4) &= ~2;
}
