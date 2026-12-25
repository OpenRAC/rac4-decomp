#include "common.h"

extern s8 D_00220A20;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A21;

/* Leaves the players page: clears two menu flags, calls func_L00_0070A0C8 and func_L00_0070A138
   with 0, and runs the base page cleanup. */
void func_L00_00756D68(s32 page) {
    D_00220A20 = 0;
    D_00220A21 = 0;
    func_L00_0070A0C8(0);
    func_L00_0070A138(0);
    func_L00_0071B478(page);
    func_L00_0071BE80(page);
}
