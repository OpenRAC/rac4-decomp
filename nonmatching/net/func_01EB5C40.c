/* Not matching yet: BYTES 175/332 (tools/try_func.py func_01EB5C40 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_00169508[];
extern s32 D_1B2640[];
extern u8 D_1B26C0[];
extern u8 D_1B2700[];

extern s32 func_01E9BDE0(void *, void *, s32 *, s32);
extern s32 func_01E9BE70(void *, void *, s32, s32, s32 *, s32);
extern s32 func_01EAB270(void *);
extern s32 func_01EAB2A0(void *, s32 *);
extern s32 func_01EAB360(u32);

s32 func_01EB5C40(void)
{
    s32 buf[4];
    s32 x;
    u32 pos = 0;
    s32 found = 0;
    s32 temp;
    s32 *p;
    s32 cur;
    s32 i;

    temp = func_01E9BDE0(D_1B26C0, D_1B2700, D_1B2640, 0x20);
    if (temp <= 0)
        return 0xC350;
    func_01EAB270(buf);
loop2:
    i = 0;
    if (temp > 0) {
        p = D_1B2640;
        cur = *p;
loop4:
        p++;
        if (func_01E9BE70(D_1B26C0, D_1B2700, cur, 8, &x, 4) == 0) {
            if ((x & 3) == 3) {
                found = 1;
                D_00169508[0] = cur;
                goto block9;
            }
            i++;
            if (i < temp) {
                cur = *p;
                goto loop4;
            }
        } else {
            return 0xC350;
        }
    }
block9:
    if (found)
        return 0;
    func_01EAB2A0(buf, &pos);
    if (pos > 0x17318)
        return 0xC350;
    func_01EAB360(2);
    goto loop2;
}
