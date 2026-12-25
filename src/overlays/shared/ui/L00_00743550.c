#include "common.h"

void func_L00_0071B478();                              /* extern */
void func_L00_0071BE80(s32);                           /* extern */

/* Leaves a menu page: runs the shared step func_L00_0071B478, then the page cleanup
   func_L00_0071BE80. */
void func_L00_00743550(s32 page) {
    func_L00_0071B478();
    func_L00_0071BE80(page);
}
