#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

extern s32 D_L41_0036D604[];
extern s32 func_00526470(void *);

/* Reports whether the profile clock and the object's mode still allow an update. */
s32 func_L41_004447E8(u8 *arg0)
{
    s32 result = 1;

    if (D_00172160.f258 == 0 && D_00172160.f1C >= 2) {
        s32 mark = (s32)D_00172160.region20.words.f218;
        s32 other = *(s32 *)((u8 *)&D_00172160 + 0x7F4);

        if (other < mark - 0xBB8) {
            s32 clock = D_L41_0036D604[0];

            if (clock > 0 && clock + 0x61A8 < mark)
                result = 0;
        }
    }
    if (arg0 != NULL) {
        s64 flag = 0;

        if (*(s32 *)(arg0 + 0x25CC) != 0x9B) {
            s32 *child = *(s32 **)(arg0 + 0x2F28);

            if (child != NULL) {
                s32 bits = child[1] != 0;

                flag = bits;
            }
        }
        if (flag == 0)
            result = 0;
        if (func_00526470(arg0) == 0)
            result = 0;
    }
    return result;
}
