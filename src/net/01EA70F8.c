/* cflags: @ee296 -Os -G0 -fno-gcse */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA71C8(void *object, s32 *out);
extern s32 func_01EA71F0(void *arg0, s32 *arg1);

/* Copies arg2 bytes from the buffer at arg1 into arg0, splitting the copy when it wraps. */
s32 func_01EA6FD0(u8 *arg0, void *arg1, u32 arg2) {
    s32 var_v0;
    u32 sp0;
    u32 sp4;

    var_v0 = 2;
    sp0 = 0;
    sp4 = 0;
    if (arg0 != 0 && arg1 != 0 && arg2 != 0) {
        var_v0 = func_01EA71C8(arg1, (s32 *)&sp0);
        if (var_v0 == 0) {
            if (sp0 >= arg2) {
                var_v0 = func_01EA71F0(arg1, (s32 *)&sp4);
                if (var_v0 == 0) {
                    if (sp4 >= arg2) {
                        func_0011A370(arg0, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10) + *(s32 *)arg1), arg2);
                    } else {
                        func_0011A370(arg0, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10) + *(s32 *)arg1), sp4);
                        func_0011A370(arg0 + sp4, (u8 *)(*(s32 *)((u8 *)arg1 + 0x10)), arg2 - sp4);
                    }
                    var_v0 = 0;
                }
                return var_v0;
            }
            return 0xC8;
        }
    }
    return var_v0;
}

extern s32 func_01EA6D50(void *);
extern s32 func_01EA6EC0(void *, void *, u32);

/* Reads a buffer's waiting count; when it is empty, resets the buffer, and when the mode is 1 copies
 * the data out, restarts it and writes it back. */
s32 func_01EA70F8(u32 *buffer, s32 mode, u8 *out) {
    s32 result;
    u32 count;

    result = 2;
    count = 0;
    if (buffer != 0) {
        if (mode != 0 && out == 0) {
            return result;
        }
        if (buffer[0] != 0) {
            result = func_01EA71C8(buffer, (s32 *)&count);
            if (result != 0) {
                return result;
            }
            if (count == 0) {
                buffer[0] = 0;
                buffer[1] = 0;
            } else if (mode == 1) {
                result = func_01EA6FD0(out, buffer, count);
                if (result != 0) {
                    return result;
                }
                result = func_01EA6D50(buffer);
                if (result != 0) {
                    return result;
                }
                result = func_01EA6EC0(buffer, out, count);
                if (result != 0) {
                    return result;
                }
            }
        }
        return 0;
    }
    return result;
}
