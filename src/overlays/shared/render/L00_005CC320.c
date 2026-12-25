/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_005CC150(s32);
s32 func_L00_005CC350();

/* Calls func_L00_005CC350, then rebuilds the lit instance lists of the light. */
void func_L00_005CC320(s32 light_index) {
    func_L00_005CC350();
    func_L00_005CC150(light_index);
}
