#include "common.h"
#include "names/pal/levels.h"

/* PAL: from rac3-decomp's func_L39_0068FA28, constants adapted */
void ignore_menu_clear_details(char *menu) {
    char **widgets = (char **)(menu + 0xd4);
    s32 i;
    *(s32 *)(menu + 0x36c) = -1;
    i = 10;
    do {
        char *widget;
        i--;
        widget = *widgets;
        (*(void (**)(char *))((*(char **)(widget + 0x58)) + 0xe4))(widget);
        widgets++;
    } while (i >= 0);
}
