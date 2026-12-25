#include "common.h"
#include "names/game.h"

extern u8 D_0030B358[];

s32 gui_context_current(void);
void func_004BFC30(s32 arg0);
void func_004C04F8(s32 arg0);

/* Shows the info panel of the selected entry (planet or cup) and clears redraw flag 4. */
void func_004BFB88(void)
{
    s32 menu;
    s32 list;
    s32 selected;
    s32 entry;
    s32 item;
    s32 type;

    menu = (s32)(D_0030B358 + gui_context_current() * 0x258);
    list = menu + 0x1EC;
    if (*(s32 *)(list + 0x50) > 0) {
        selected = *(s32 *)(list + 0x54);
        if (selected < 0) {
            entry = 0;
        } else {
            entry = *(s32 *)(list + 0x34) + selected * 0x18;
        }
        item = *(s32 *)(entry + 8);
        type = *(s32 *)(item + 8);
        if (type == 0) {
            func_004BFC30(item);
        } else if (type == 1) {
            func_004C04F8(item);
        }
    }
    *(s32 *)(menu + 4) &= -5;
}
