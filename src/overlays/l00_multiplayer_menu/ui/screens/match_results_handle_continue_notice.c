#include "common.h"
#include "names/levels.h"

u8 D_00221108 = 0;
u8 D_00221109 = 0;

/* from rac3-decomp's func_L04_003796C8 */
s32 match_results_handle_continue_notice(void) {
    D_00221108 = 1;
    D_00221109 = 1;
    return 2;
}
