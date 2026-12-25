/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void dnas_memmove(s32, s32, s32, s32, s32, s32, s32, s32);

/* Copies count bytes from src to dst, allowing overlap; does nothing when the count is 0. */
void mem_move_checked_mp_menu(s32 dst, s32 src, s32 count, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (count) {
        dnas_memmove(dst, src, count, arg3, arg4, arg5, arg6, arg7);
    }
}
