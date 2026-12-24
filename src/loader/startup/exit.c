/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/loader.h"

extern void loader_init_tlb_for_memory(void);
extern void loader_exit_system_call(s32);

/* Copies n bytes. */
s32 loader_copy_bytes(u8 *dst, u8 *src, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

/* Puts the TLB entries back before the program ends. */
void loader_exit_init_tlb(void) {
    loader_init_tlb_for_memory();
}

/* Ends the program. */
void loader_exit_with_tlb_reset(s32 status) {
    loader_exit_init_tlb();
    loader_exit_system_call(status);
}
