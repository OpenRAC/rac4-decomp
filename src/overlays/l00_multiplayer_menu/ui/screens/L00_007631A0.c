#include "common.h"

void func_L00_0071B478();                              /* extern */
void func_L00_0071BB58(s32);                           /* extern */
void func_L00_0071BC68(s32);                           /* extern */

/* Runs the shared menu steps func_L00_0071B478, func_L00_0071BC68 and func_L00_0071BB58 on the
   screen. */
void func_L00_007631A0(s32 menu) {
    func_L00_0071B478();
    func_L00_0071BC68(menu);
    func_L00_0071BB58(menu);
}
