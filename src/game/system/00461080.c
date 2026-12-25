#include "common.h"

extern s32 D_0021DD38;


void func_00460018();                                  /* extern */

/* Calls an empty hook and clears D_0021DD38. */
void func_00461080(void) {
    func_00460018();
    D_0021DD38 = 0;
}
