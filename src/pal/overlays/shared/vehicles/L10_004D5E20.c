#include "common.h"
#include "names/pal/game.h"
extern void func_L01_005A8A28(u8 *);
extern void func_L10_004D59E8(void *);
extern s32 func_L01_00550790(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, u8, s32);
extern u8 D_L10_002227A0;
extern void *D_L10_00294440[];

// Clear the pvar timers, follow the path table, reset the moby and enter state 2.
void func_L10_004D5E20(u8 *moby) {
    u8 *vars;
    s32 i;
    u8 *cursor;
    void *entry;

    vars = *(u8 **)(moby + 0xAC);
    vars[0x425] = 0;
    func_L01_005A8A28(moby);
    vars[0x450] = 0;
    i = 1;
    vars[0x451] = 0;
    cursor = vars + 0x453;
    do {
        *cursor = 0;
        i -= 1;
        cursor -= 1;
    } while (i >= 0);
    entry = D_L10_00294440[*(s32 *)(vars + 0x3FC)];
    if (entry != 0) {
        func_L10_004D59E8(entry);
    }
    func_L01_00550790((s32)&D_L10_002227A0, (s32)moby, (s32)(moby + 0x10),
                      (s32)(moby + 0xF0), 0, 0, 0);
    moby_set_state(moby, 2, 1);
}
