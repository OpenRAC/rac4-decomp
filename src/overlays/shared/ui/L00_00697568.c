#include "common.h"

/* Returns the value at +0x2674 of the GUI page held by the handle. */
s32 func_L00_00697568(char **page_handle) {
    return *(s32 *)(*page_handle + 9844);
}
