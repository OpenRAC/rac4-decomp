#include "common.h"

extern s8 D_00220A21;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A20;

/* Runs when the create game screen closes: clears the two text focus widgets and flags, then
   does the base screen's closing steps. */
void func_L00_0072C570(s32 menu) {
    func_L00_0070A138(0);
    func_L00_0070A0C8(0);
    D_00220A21 = 0;
    D_00220A20 = 0;
    func_L00_0071B478(menu);
    func_L00_0071BE80(menu);
}
