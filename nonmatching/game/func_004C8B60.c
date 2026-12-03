/* Not matching yet: SIZE ours 264 / retail 272 (tools/try_func.py func_004C8B60 --diff). Not part of the build. */
#include "common.h"

extern u8 D_30D188[];
extern u8 D_30E494[];
extern void func_0049C290(s32 param, s32 count);
extern void func_004A1170(void *arg0);
extern void func_004A1240(void *list, s32 index);
extern void func_004A1440(void *arg0, void *arg1, s32 arg2);
extern s32 func_004E6048(void *arg0, s32 arg1, u8 arg2, s32 arg3);

void func_004C8B60(void)
{
    u8 *base = D_30E494;
    u8 *p = base - 0xF00;
    s32 s2;
    s32 n;
    s32 s3;
    s32 i;

    s2 = *(s32 *)(base + 0x54);
    func_004A1170(base);
    n = func_004E6048(p, 0x40, *(u8 *)(base + 0x94), 0);
    s3 = n - 1;
    if (n > 0) {
        if (n - 1 >= 0) {
            i = n;
            do {
                func_004A1440(base, p, -1);
                p += 0x24;
                i -= 1;
            } while (i != 0);
        }
        if (s3 < s2) {
            s2 = s3;
        }
        func_004A1240(base, (s2 > -1) ? s2 : 0);
        func_0049C290(0, 1);
    } else {
        func_0049C290(0, 0);
    }
    *(s32 *)(D_30D188 + 4) = (*(s32 *)(D_30D188 + 4) & ~1) | 2;
}
