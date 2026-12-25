/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0071BE80(s32);
s32 func_L00_005FED90(s32, s32, s32);
s32 func_L00_0071B478();

/* Closes the results screen: runs the base menu close and resets the shared display effect. */
void mp_results_close(s32 menu) {
    func_L00_0071B478();
    func_0071BE80(menu);
    func_L00_005FED90(0, 0, 0x400);
}
