#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 func_004CCE70(s32);
extern s32 func_004CCFD0(void);
extern u8 func_0047D278(s32);
extern u8 item_select_screens[];
extern s32 D_0030EA70[];

s32 D_00221918 = 0;

/* Returns the page shown for entry arg0 of the current player, filling the table on first use; its last entry is page 15. */
s32 func_004CCEC8(s32 arg0)
{
    u8 *player = item_select_screens + gui_context_current() * 0x64;
    s32 value;
    s32 last = 0xF;

    if (arg0 == 8) {
        return func_004CCE70(*(s32 *)(player + 0x38));
    }
    if (arg0 == 9) {
        return func_004CCFD0();
    }
    value = 0xB;
    if (func_0047D278(5) != 0) {
        value = 0xC;
    }
    if (D_00221918 == 0) {
        s32 *table = D_0030EA70;

        table[1] = 0x11;
        table[2] = 0xE;
        table[3] = value;
        table[5] = 3;
        table[6] = 4;
        table[7] = 2;
        table[8] = 9;
        table[9] = 0x12;
        table[10] = 0xD;
        table[4] = 1;
        table[11] = last;
        table[0] = 0x10;
        D_00221918 = 1;
    }
    return D_0030EA70[arg0];
}
