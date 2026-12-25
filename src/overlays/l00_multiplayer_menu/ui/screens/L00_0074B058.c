#include "common.h"

extern s8 D_00220A20;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A21;

/* Closes the main online menu: clears two menu flags, detaches the two objects set through
   func_L00_0070A0C8 and func_L00_0070A138, and runs the common page shutdown. */
void func_L00_0074B058(s32 screen) {
    D_00220A20 = 0;
    D_00220A21 = 0;
    func_L00_0070A0C8(0);
    func_L00_0070A138(0);
    func_L00_0071B478(screen);
    func_L00_0071BE80(screen);
}
