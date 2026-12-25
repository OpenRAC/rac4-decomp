#include "common.h"

/* Returns the address of the widget's four focus neighbor names, at offset 0x84. */
s32 func_01EF3DFC(s32 widget) {
    return widget + 0x84;
}
