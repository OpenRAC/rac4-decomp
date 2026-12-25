/* cflags: -mno-split-addresses */
#include "common.h"




/* Runs two empty counting loops and returns its argument; an empty constructor. */
s32 func_L01_006B3B20(s32 object) {
    s32 var_v1;
    s32 var_v1_2;

    var_v1 = 1;
    do {
        var_v1 -= 1;
    } while (var_v1 != -1);
    var_v1_2 = 1;
    do {
        var_v1_2 -= 1;
    } while (var_v1_2 != -1);
    return object;
}
