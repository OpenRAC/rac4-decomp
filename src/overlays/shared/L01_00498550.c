/* cflags: -O1 */
#include "common.h"

extern s32 D_0021E824[];
extern s32 D_0021E828;

/* State 0x1F7 can bypass the usual threshold check. */
s32 func_L01_00498550(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);

    if (D_0021E824[0] == 0 && D_0021E828 == 1 && *(s32 *)(data + 0x58) == 0x1F7)
        return 1;
    return *(s32 *)(data + 0x54) <= *(s32 *)(data + 4);
}
