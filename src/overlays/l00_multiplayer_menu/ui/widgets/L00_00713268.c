#include "common.h"

/* Returns the active byte. */
u8 func_L00_00713268(void *menu) {
    return *(u8 *)((u8 *)menu + 1328);
}
