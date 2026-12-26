/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124488 (NTSC-U func_00124488, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 a;
    s32 b;
} Type1;

extern Type1 tlb_syscall_patch_table[8];
extern s32 exec_args_area;
extern u8 tlb_kernel_code_image[];
extern s32 kernel_syscall_91_2(s32);
extern void kernel_syscall_116_2(s32, s32);
extern void kernel_syscall_90(u32, void *, s32);
extern void flush_cache(s32);

/* Installs the TLB system calls: registers the first handler, copies 0x330 bytes of code to
   0x80075000, flushes the caches and registers the remaining entries of the table, then stores
   the address of call 3. */
void InitTLBFunctions(void) {
    u32 i;

    kernel_syscall_116_2(tlb_syscall_patch_table[0].a, tlb_syscall_patch_table[0].b);
    kernel_syscall_90(0x80075000, tlb_kernel_code_image, 0x330);
    flush_cache(0);
    flush_cache(2);
    kernel_syscall_116_2(tlb_syscall_patch_table[1].a, tlb_syscall_patch_table[1].b);
    kernel_syscall_116_2(tlb_syscall_patch_table[2].a, tlb_syscall_patch_table[2].b);
    for (i = 3; i < 8; i++) {
        kernel_syscall_116_2(tlb_syscall_patch_table[i].a, kernel_syscall_91_2(tlb_syscall_patch_table[i].a));
    }
    exec_args_area = kernel_syscall_91_2(3);
}
