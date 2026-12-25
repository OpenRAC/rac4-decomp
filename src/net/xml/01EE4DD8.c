/* cflags: -G0 */
#include "common.h"

extern s32 D_0016AC68;

/* Stores a global hook at D_0016AC68, probably the XML library's allocation function. */
void func_01EE4DD8(s32 func) {
    D_0016AC68 = func;
}
