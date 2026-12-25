#include "common.h"

void func_L00_0071B478();                              /* extern */
void func_L00_0071BB58(s32);                           /* extern */
void func_L00_0071BC68(s32);                           /* extern */

/* Closes the list popup: runs the base menu close and two more cleanup routines. */
void func_L00_00749218(s32 menu) {
    func_L00_0071B478();
    func_L00_0071BC68(menu);
    func_L00_0071BB58(menu);
}
