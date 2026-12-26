#include "common.h"
#include "names/levels.h"

/* Tail-free wrapper: calls func_0062CAC8 with a2 = -1, passing a0 and a1 through. */
extern void func_0062CAC8();

/* Calls func_0062CAC8 with the two arguments and -1 as the third. */
void hud_popup_show_message_default_mp_menu(s32 a0, s32 a1) {
    func_0062CAC8(a0, a1, -1);
}
