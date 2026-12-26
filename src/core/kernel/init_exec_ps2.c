/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124CB8 (NTSC-U func_00124CB8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 PatchIsNeeded();
typedef struct { u32 a; u32 b; } Type1;
extern Type1 exec_program_patch_table[3];
extern u8 exec_program_kernel_image[];
extern void kernel_syscall_116_4(u32, u32);
extern void kernel_syscall_90_2(u32, void *, s32);
extern u32 kernel_syscall_91_3(u32);
extern void flush_cache(s32);
/* When the kernel needs it, copies the ExecPS2 patch to 0x80074000, flushes the caches and
   registers its system calls. */
void InitExecPS2(void) {
    u32 i;
    Type1 *p;
    if (PatchIsNeeded() == 0) {
        return;
    }
    kernel_syscall_116_4(exec_program_patch_table[0].a, exec_program_patch_table[0].b);
    kernel_syscall_90_2(0x80074000, exec_program_kernel_image, 0x7A8);
    flush_cache(0);
    flush_cache(2);
    kernel_syscall_116_4(exec_program_patch_table[1].a, exec_program_patch_table[1].b);
    for (i = 2, p = &exec_program_patch_table[2]; i < 3; i++, p++) {
        kernel_syscall_116_4(p->a, kernel_syscall_91_3(p->a));
    }
}
