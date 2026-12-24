/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 D_001B26C0[];
extern u8 D_001B2700[];
extern s32 D_001B2640[];
extern s32 D_00169508[];
extern s32 func_01E9BDE0(void *, void *, void *, s32);
extern s32 func_01E9BE70(void *, void *, s32, s32, void *, s32);
extern s32 func_01EAB270(void *);
extern s32 func_01EAB2A0(void *, u32 *);
extern s32 func_01EAB360(u32);

/* Waits until one of the listed ids reports state 3 and keeps it, giving up after a time limit. */
s32 func_01EB5C40(void)
{
    s32 timer[4];
    s32 info;
    u32 elapsed = 0;
    s32 n;
    s32 i;
    s32 found = 0;

    n = func_01E9BDE0(D_001B26C0, D_001B2700, D_001B2640, 0x20);
    if (n <= 0) {
        return 0xC350;
    }
    func_01EAB270(timer);
    while (!found) {
        for (i = 0; i < n; i++) {
            s32 id = D_001B2640[i];
            if (func_01E9BE70(D_001B26C0, D_001B2700, id, 8, &info, 4) != 0) {
                return 0xC350;
            }
            if ((info & 3) == 3) {
                D_00169508[0] = id;
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
        func_01EAB2A0(timer, &elapsed);
        if (elapsed > 0x17318) {
            return 0xC350;
        }
        func_01EAB360(2);
    }
    return 0;
}
