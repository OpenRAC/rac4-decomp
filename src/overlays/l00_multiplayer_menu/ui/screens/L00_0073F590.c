#include "common.h"

/* Clears the 11 player detail widgets from +0xD4 and forgets the player last shown. */
void func_L00_0073F590(char *menu) {
    char **widgets = (char **)(menu + 0xd4);
    s32 i;
    *(s32 *)(menu + 0x36C) = -1;
    i = 10;
    do {
        char *widget;
        i--;
        widget = *widgets;
        (*(void (**)(char *))((*(char **)(widget + 0x58)) + 0xe4))(widget);
        widgets++;
    } while (i >= 0);
}
