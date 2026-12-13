#include "common.h"

extern u32 D_002213F4;
extern u32 D_00221410;
extern s32 D_0021EDD4;
extern s32 func_004776C8(s32);

/* Validate in order, with two successful predicate arms and one failure exit. */
s32 func_004776D8(void *arg0)
{
    u8 *payload;

    if (arg0 == NULL)
        return 0;
    if ((u32)arg0 >= D_002213F4 &&
        (u32)arg0 <= D_00221410) {
        if (D_0021EDD4 == 1) {
            payload = *(u8 **)((u8 *)arg0 + 0x24);
            if (payload != NULL && payload[0x46] == 9)
                return 1;
        } else {
            if (func_004776C8(*(s16 *)((u8 *)arg0 + 0xBC)) != 0)
                return 1;
        }
    }
    return 0;
}
