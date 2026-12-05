/* Not matching yet: BYTES 89/240 (tools/try_func.py func_01ECE588 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x10C]; u32 f10C; } Ctx;
extern Ctx *D_00167F38;
extern u8 *func_01EC9A08(u32);

/* Scan for the first index whose record is empty and whose next arg0-1 slots
   are all empty; returns the index, or -1. */
u32 func_01ECE588(u32 arg0)
{
    u32 i;
    u32 next;
    s32 end;
    s32 j;
    s32 found;
    u8 *p;

    if (arg0 < D_00167F38->f10C) {
        if (D_00167F38->f10C != arg0) {
            i = 0;
            do {
                p = func_01EC9A08(i);
                next = i + 1;
                if (p != 0) {
                    if (*p == 0) {
                        found = 1;
                        end = i + arg0;
                        j = next;
                        while (j < end) {
                            u8 *q = func_01EC9A08(j);
                            j++;
                            if (*q != 0) {
                                found = 0;
                                break;
                            }
                        }
                        if (found != 0) {
                            return i;
                        }
                    }
                }
                i = next;
            } while (i < D_00167F38->f10C - arg0);
        }
    }
    return 0xFFFFFFFF;
}
