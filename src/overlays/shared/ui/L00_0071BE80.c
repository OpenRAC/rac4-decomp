#include "common.h"

void func_L00_0071BB58(s32);                           /* extern */
void func_L00_0071BC68(s32);                           /* extern */
void func_L00_0071BDC0();                              /* extern */

/* Releases a menu page's shared resources by running its three cleanup steps in turn. */
void func_L00_0071BE80(s32 page) {
    func_L00_0071BDC0();
    func_L00_0071BC68(page);
    func_L00_0071BB58(page);
}
