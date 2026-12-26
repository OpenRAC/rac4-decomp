#include "common.h"
#include "names/levels.h"

void exhaust_flames_set_enabled();                             /* extern */

/* Calls `exhaust_flames_set_enabled` with 1. */
void func_L00_00688260(void) {
    exhaust_flames_set_enabled(1);
}
