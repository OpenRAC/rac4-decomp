#include "common.h"

void func_L00_0071B478();                              /* extern */
void func_L00_0071BB58(s32);                           /* extern */
void func_L00_0071BC68(s32);                           /* extern */

/* Leaves a screen: closes its widgets, releases its frame slot and pops its layout. */
void func_L00_0071C670(s32 screen) {
    func_L00_0071B478();
    func_L00_0071BC68(screen);
    func_L00_0071BB58(screen);
}
