#include "common.h"

extern s8 D_00220A20;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A21;

/* Leaves the player list screen: clears the input focus globals and closes widgets and frame. */
void func_L00_0071DF60(s32 screen) {
    D_00220A20 = 0;
    D_00220A21 = 0;
    func_L00_0070A138(0);
    func_L00_0070A0C8(0);
    func_L00_0071B478(screen);
    func_L00_0071BE80(screen);
}
