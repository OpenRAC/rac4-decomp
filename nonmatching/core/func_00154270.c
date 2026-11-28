/* Not matching yet: BYTES 12/284 (tools/try_func.py func_00154270 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G8 */
#include "common.h"

extern s32 D_1BCC28[];
extern void func_00126BC0(s32);
extern void func_00126BE0(s32);

s32 func_00154270(s32 arg0, s32 *arg1)
{
    s32 i;
    s32 count;
    s32 state;
    s32 *p;
    s32 *e1;
    s32 *e0;

    p = D_1BCC28;
    if (p[0x10] < arg0 || arg0 < 0 || arg1 == 0)
        return 0x80000004;

    *arg1 = -1;
    i = 0;
    if (D_1BCC28[0x10] > 0) {
        p = p + 0x22;
        count = D_1BCC28[0x10];
        e1 = p;
        do {
            if (e1[6] == arg0) {
                state = e1[7];
                if (state == 4)
                    return 0x80000005;
                if (state == 6)
                    return 0x80000006;
                if (state == 2) {
                    e0 = p - 0x22;
                    func_00126BE0(e0[11]);
                    e1[5] = i + 1;
                    e1[7] = 4;
                    e0[22] = e0[22] + 1;
                    func_00126BC0(e0[11]);
                    *arg1 = e1[5];
                    return 0;
                }
            }
            i++;
            e1 = e1 + 0x44;
        } while (i < count);
    }
    return 0x80000002;
}
