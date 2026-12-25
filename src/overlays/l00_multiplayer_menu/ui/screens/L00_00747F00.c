#include "common.h"

void func_L00_007180F8();                              /* extern */
void func_L00_0071B690();                              /* extern */

/* Runs the base menu post-draw and then the join screen's own draw step. */
void func_L00_00747F00(void) {
    func_L00_0071B690();
    func_L00_007180F8();
}
