#include "common.h"

void func_L00_0071B478();                              /* extern */
void func_L00_0071BB58(s32);                           /* extern */

/* Runs func_L00_0071B478 and then func_L00_0071BB58, which pops the menu stack by one. */
void func_L00_0075EF10(s32 page) {
    func_L00_0071B478();
    func_L00_0071BB58(page);
}
