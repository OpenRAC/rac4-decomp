#include "common.h"

/* PAL: from rac3-decomp's func_L39_0068FA28, constants adapted */
void func_L00_00743D38(char *menu) {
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
