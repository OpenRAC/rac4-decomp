/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 func_L00_005C9F50(s32);
extern s32 D_00221758;
extern s32 D_0022175C[];
extern s32 D_00221760[];
extern s32 D_00221764[];

/* loads the four multiplayer-menu entries 0x3444..0x3447 into the table at D_00221758 */
void func_L00_00764D88(void) {
    D_00221758 = func_L00_005C9F50(0x3444);
    D_0022175C[0] = func_L00_005C9F50(0x3445);
    D_00221760[0] = func_L00_005C9F50(0x3446);
    D_00221764[0] = func_L00_005C9F50(0x3447);
}
