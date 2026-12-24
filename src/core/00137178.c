/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern void (*D_001AD5C8)(s32);
extern void *D_001AD5CC;
extern s32 D_001AD5D0;
extern s32 D_00165FE4;

/* cd_dispatch_power_event: Invoke the power handler with its argument and saved global
 * pointer unless registration is in progress. */
void func_00137178(void) {
    void (*handler)(s32) = D_001AD5C8;

    if (handler != 0 && D_00165FE4 == 0) {
        void *savedGp = CpuLoadGp(&D_001AD5CC);
        handler(D_001AD5D0);
        CpuSetGp(savedGp);
    }
}
