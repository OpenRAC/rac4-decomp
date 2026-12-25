/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124ED8 (NTSC-U func_00124ED8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 exec_args_area;
extern s32 copy_exec_args_to_kernel();
extern void func_001267E0(char *p, s32 arg1, char *s);
extern void func_0012D9D0();

/* Copies the program name and arguments into kernel memory, resets the TLB and runs the new
   program through the ExecPS2 system call. */
void load_exec_ps2(char *name, s32 argc, char **argv) {
    char *strings;
    strings = copy_exec_args_to_kernel(name, argc, argv);
    func_0012D9D0();
    func_001267E0(strings, argc, exec_args_area + 4);
}
