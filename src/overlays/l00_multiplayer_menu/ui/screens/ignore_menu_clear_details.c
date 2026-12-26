#include "common.h"
#include "names/levels.h"

/* Clears the 11 player detail widgets from +0xD4 and forgets the player last shown. */
void ignore_menu_clear_details(char *menu) {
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
