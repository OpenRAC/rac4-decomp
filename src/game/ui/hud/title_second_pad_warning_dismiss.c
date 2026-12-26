#include "common.h"
#include "names/game.h"

extern s32 D_0021F668;

/* Clears the flag that marks the message box of `title_menu_choose_second` as shown. */
void title_second_pad_warning_dismiss(void) {
    D_0021F668 = 0;
}
