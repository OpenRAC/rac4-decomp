#include "common.h"
/* Returns bit 1 of the byte at +0x55 of the moby, or of the moby at pvars +0x108 when the kind
   at +0x69 is 3. */
s32 func_L15_004E38A8(const u8 *moby)
{
    const u8 *pvars = *(const u8 *const *)(moby + 0xAC);
    if (moby[0x69] == 3) {
        const u8 *body = *(const u8 *const *)(pvars + 0x108);
        return body[0x55] & 2;
    }
    return moby[0x55] & 2;
}
