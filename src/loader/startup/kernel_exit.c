/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

extern void loader_exit_with_tlb_reset(s32);

/* The library's _exit(): ends the program. */
void loader_kernel_exit(s32 status) {
    loader_exit_with_tlb_reset(status);
}
