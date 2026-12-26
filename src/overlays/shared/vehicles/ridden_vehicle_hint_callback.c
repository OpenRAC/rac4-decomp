/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005C83A0();
s32 func_L00_0066B1A8();
s32 func_L00_0066D468(s32, s32, s32);

/* Callback of the vehicle hint: calls four menu and overlay routines. */
void ridden_vehicle_hint_callback(void) {
    func_L00_0066D468(0xE, 0, 0);
    func_L00_0066B1A8();
    func_L00_0066B1A8();
    func_L00_005C83A0();
}
