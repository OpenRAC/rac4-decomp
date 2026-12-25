#include "common.h"

void func_00126AC0();                                  /* extern */
void func_00161CF0();                                  /* extern */

/* Headset thread: waits in func_00126AC0 and then services the headset, forever. */
void func_00161890(void) {
loop_1:
    func_00126AC0();
    func_00161CF0();
    goto loop_1;
}
