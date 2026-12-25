#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 mode, flags;
    char pad[0x1304];
    char context[0x6C];
} State;
extern State vendor_menu;
extern void func_004C92C0(void), func_004C8B60(void), func_004C8C70(void), func_004C8EF8(void);
extern void func_005014B0(void *);
extern s32 ui_list_update(void *);
/* Per-frame update of the shop screen: advances the mode word at +0, then runs the list refresh,
   preview refresh and bolt counter as flagged. */
void func_004C8768(void *descriptor)
{
    switch (vendor_menu.mode) {
    case 0:
        vendor_menu.mode = 2;
        break;
    case 2:
        func_004C92C0();
        break;
    case 1:
        func_005014B0(descriptor);
        break;
    }
    if (vendor_menu.flags & 1)
        func_004C8B60();
    ui_list_update(vendor_menu.context);
    if (vendor_menu.flags & 2)
        func_004C8C70();
    if (vendor_menu.flags & 4)
        func_004C8EF8();
}
