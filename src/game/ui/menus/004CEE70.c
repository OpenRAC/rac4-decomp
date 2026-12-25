#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int gui_context_current(void);
extern char challenge_menu_screens[];
extern void func_004A13A0(void *, float *, float *, float *, float *);
extern void func_0049BFC0(int, int, int, float, float, float, float);
/* Takes the rectangle of the selected row of the current player's level challenge list screen
   from its list, hands it to func_0049BFC0 and clears dirty bit 4. */
void func_004CEE70(void)
{
    float a, b, c, d;
    int i = gui_context_current();
    char *p = challenge_menu_screens + i * 0x103C;
    func_004A13A0(p + 0xF90, &a, &b, &c, &d);
    func_0049BFC0(i, 0, 0, a, b, c, d);
    *(int *)(p + 8) &= ~4;
}
