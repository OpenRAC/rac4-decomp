/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124A80 (NTSC-U func_00124A80, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u32 syscall_table_patch_entries[4];
extern u32 system_call_table_address;
extern void kernel_syscall_116_3(u32, u32);
extern u32 kernel_syscall_131(u32, u32, void *);
extern void kFindAddress(void);
extern void kernel_copy_words(void);

/* Finds the address of the kernel's system call table: installs two helper calls, scans kernel
   memory for references to each until both point at the same base, and stores it. */
void InitSystemCallTableAddress(void) {
    u32 match_a;
    u32 match_b;
    u32 base_a;
    u32 base_b;

    kernel_syscall_116_3(syscall_table_patch_entries[0], syscall_table_patch_entries[1]);
    kernel_syscall_116_3(syscall_table_patch_entries[2], syscall_table_patch_entries[3]);
    match_a = kernel_syscall_131(0x80000000, 0x80080000, kFindAddress);
    match_b = kernel_syscall_131(0x80000000, 0x80080000, kernel_copy_words);
    base_a = match_a - 0x20C;
    base_b = match_b - 0x168;
    while (base_a != base_b) {
        if (base_a < base_b) {
            match_a = kernel_syscall_131(match_a + 4, 0x80080000, kFindAddress);
            base_a = match_a - 0x20C;
        } else {
            match_b = kernel_syscall_131(match_b + 4, 0x80080000, kernel_copy_words);
            base_b = match_b - 0x168;
        }
    }
    system_call_table_address = base_a;
}
