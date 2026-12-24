/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

extern s32 func_00137448(s32);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 D_001AD5C0;
extern void *volatile D_001AD5C4; /* volatile: read by the disc callback, from the SIF interrupt */

/* cd_set_callback: Replace the disc completion callback and save its global pointer. Return
 * the previous callback or zero if a command is still busy. */
s32 func_00136DA8(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;

    if (func_00137448(1) != 0) {
        return 0;
    }
    restoreInterrupts = func_0012D420();
    previous = D_001AD5C0;
    D_001AD5C0 = callback;
    D_001AD5C4 = CpuGp();
    if (restoreInterrupts != 0) {
        func_0012D470();
    }
    return previous;
}
