#include "common.h"

extern s8 D_00220A20;

void func_L00_0070A0C8();                             /* extern */
void func_L00_0070A138();                             /* extern */
void func_L00_0071B478(s32);                           /* extern */
void func_L00_0071BE80(s32);                           /* extern */
extern s8 D_00220A21;

/* Closes the ignore list screen: clears two globals, resets the two widgets' shared state and
   releases the page resources. */
void func_L00_0073EBC0(s32 menu) {
    D_00220A20 = 0;
    D_00220A21 = 0;
    func_L00_0070A138(0);
    func_L00_0070A0C8(0);
    func_L00_0071B478(menu);
    func_L00_0071BE80(menu);
}
