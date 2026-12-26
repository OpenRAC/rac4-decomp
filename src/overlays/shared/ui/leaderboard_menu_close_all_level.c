/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

void menu_close_all_request();
s32 func_00622C00(s32, s32);
s32 func_0069DC90();

/* Sets the flag D_0021EEBF and sends the current context's menu to page -1, which probably
   closes the menu. */
void leaderboard_menu_close_all_level(void) {
    menu_close_all_request();
    func_00622C00(func_0069DC90(), -1);
}
