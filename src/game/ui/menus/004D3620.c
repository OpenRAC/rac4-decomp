#include "common.h"
#include "names/game_data.h"

extern void func_0045CA60(s32, s32, s32);
extern s32 func_0047F568(s32, s32, s32, u32, u32);
extern void func_0047F768(s32, s32);
extern void func_004E5550(void);
extern s32 pause_menu[];

/* Dispatches a handler based on the current mode at offset 0x54. */
void func_004D3620(void) {
    switch (pause_menu[0x15]) {
    case 5:
        func_004E5550();
        func_0047F768(0, 0);
        break;
    case 3:
        func_0047F568(4, 1, 10, 0, 0);
        break;
    case 1:
        func_0045CA60(pause_menu[0x16], 0, -1);
        func_0047F768(0, 0);
        break;
    case 6:
        func_0047F768(0, 0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    }
}
