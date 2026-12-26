/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124FB8 (NTSC-U func_00124FB8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libkernl: patch IOP memory from the address/value table when the IOP is not yet up; 2.9-ee-991111 */
typedef struct { u32 a; u32 v; } Type1;

extern void kernel_syscall_116_6(u32, u32);
extern void kernel_syscall_90_4(u32, void *, s32);
extern u32 kernel_syscall_91_4(u32);
extern void flush_cache(s32);
extern Type1 alarm_syscall_patch_table[];
extern u8 alarm_kernel_code_image[];
extern u8 alarm_dispatch_code_image[];

/* Installs the alarm system calls unless bit 8 of the register at 0x10001810 is already set:
   copies two code blocks into kernel memory, flushes the caches and registers the table entries. */
void InitAlarm(void) {
    u32 i;

    if (*(volatile u32 *)0x10001810 & 0x100) {
        return;
    }
    kernel_syscall_116_6(alarm_syscall_patch_table[0].a, alarm_syscall_patch_table[0].v);
    kernel_syscall_90_4(0x80076000, alarm_kernel_code_image, 0x740);
    kernel_syscall_90_4(0x82000, alarm_dispatch_code_image, 0x28);
    flush_cache(0);
    flush_cache(2);
    kernel_syscall_116_6(alarm_syscall_patch_table[1].a, alarm_syscall_patch_table[1].v);
    for (i = 2; i < 8; i++) {
        kernel_syscall_116_6(alarm_syscall_patch_table[i].a, kernel_syscall_91_4(alarm_syscall_patch_table[i].a));
    }
}
