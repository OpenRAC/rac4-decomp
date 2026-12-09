/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "common.h"

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA7248(void *arg0, s32 *arg1);

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u8 *f10;
} Type1;

/* Appends arg2 bytes from arg1 into the ring buffer at arg0, splitting the copy on wrap. */
s32 func_01EA6EC0(Type1 *arg0, u8 *arg1, u32 arg2) {
    s32 var_v0;
    u32 sp0;

    var_v0 = 2;
    sp0 = 0;
    if (arg0 != 0 && arg1 != 0 && arg2 != 0) {
        var_v0 = func_01EA7248(arg0, (s32 *)&sp0);
        if (var_v0 == 0) {
            if (sp0 >= arg2) {
                u32 tail = arg0->f8 - arg0->f4;
                if (tail >= arg2) {
                    func_0011A370(arg0->f10 + arg0->f4, arg1, arg2);
                    arg0->fC += arg2;
                    arg0->f4 += arg2;
                    if (arg0->f4 == arg0->f8) {
                        arg0->f4 = 0;
                    }
                } else {
                    func_0011A370(arg0->f10 + arg0->f4, arg1, tail);
                    arg0->fC += tail;
                    arg2 -= tail;
                    func_0011A370(arg0->f10, arg1 + tail, arg2);
                    arg0->fC += arg2;
                    arg0->f4 = arg2;
                }
                return 0;
            }
            return 0xC8;
        }
    }
    return var_v0;
}
