/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124DB8 (NTSC-U func_00124DB8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char *exec_args_area;
extern int exit_syscall_patch_entry[];
extern void kernel_syscall_116_5(int a, int b);
extern void *kernel_syscall_90_3(void *dst, void *src, int n);
extern int libc_strlen();

/* Packs a program name and up to 15 argument strings into the kernel argument area as a pointer
   table followed by the strings. Returns the address of the string block. */
char *copy_exec_args_to_kernel(char *name, int argc, char **argv)
{
    char *slot;
    char *cursor;
    char *strings;
    int len;
    int i;

    slot = exec_args_area;
    cursor = slot + 0x40;
    strings = cursor;
    kernel_syscall_116_5(exit_syscall_patch_entry[0], exit_syscall_patch_entry[1]);
    if (argc >= 16) {
        argc = 15;
    }
    kernel_syscall_90_3(slot, &cursor, 4);
    slot += 4;
    len = libc_strlen(name) + 1;
    kernel_syscall_90_3(cursor, name, len);
    cursor += len;
    for (i = 0; i < argc; i++) {
        kernel_syscall_90_3(slot, &cursor, 4);
        slot += 4;
        len = libc_strlen(argv[i]) + 1;
        kernel_syscall_90_3(cursor, argv[i], len);
        cursor += len;
    }
    return strings;
}
