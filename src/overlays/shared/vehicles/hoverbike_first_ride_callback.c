/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0051AAA8();
s32 func_005D5478();
s32 func_005D7788(s32, s32, s32);

/* Callback of the overlay the hoverbike opens during its first ride. */
void hoverbike_first_ride_callback(void) {
    func_005D7788(0xE, 0, 0);
    func_005D5478();
    func_005D5478();
    func_0051AAA8();
}
