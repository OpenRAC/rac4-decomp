/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_L00_00533588(s32, s32, s32, s32, s32, s32, s32, s32);

/* Copies count bytes from src to dst; does nothing when the count is 0. */
void mem_copy_checked_mp_menu(s32 dst, s32 src, s32 count, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (count) {
        func_L00_00533588(dst, src, count, arg3, arg4, arg5, arg6, arg7);
    }
}
