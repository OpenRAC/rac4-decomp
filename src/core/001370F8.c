/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 D_00166008;
extern void *D_001AD5C8;
extern void *D_001AD5CC;
extern s32 D_001AD5D0;
extern s32 func_001371D0(void);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);

/* cd_set_power_handler: Register handler and argument for console power events and return the
 * previous handler. Install the SIF event hook on first use. */
void *func_001370F8(void *handler, s32 argument) {
    void *previous;
    s32 restoreInterrupts;

    if (D_00166008 < 0)
        func_001371D0();
    restoreInterrupts = func_0012D420();
    previous = D_001AD5C8;
    D_001AD5D0 = argument;
    D_001AD5C8 = handler;
    CpuStoreGp(&D_001AD5CC);
    if (restoreInterrupts)
        func_0012D470();
    return previous;
}
