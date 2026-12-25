#include "common.h"

extern s8 D_00220A20;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A21;

/* Clears the bytes D_00220A20 and D_00220A21, calls two functions with 0, then runs the two
   shared menu steps with the menu; probably the screen's leave handler. */
void func_L00_007600C0(s32 menu) {
    D_00220A20 = 0;
    D_00220A21 = 0;
    func_L00_0070A0C8(0);
    func_L00_0070A138(0);
    func_L00_0071B478(menu);
    func_L00_0071BE80(menu);
}
