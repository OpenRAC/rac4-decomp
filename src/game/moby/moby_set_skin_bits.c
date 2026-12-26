#include "common.h"
#include "names/game.h"
/* When the moby's data at +0x24 has byte 0xB set, rewrites bits 11 to 14 of its halfword at
   +0x36 with the value (10 gives 0x5000) and sets bit 15. */
void moby_set_skin_bits(char *moby, int value)
{
    unsigned char *q = *(unsigned char **)(moby + 0x24);
    if (q && q[0xB]) {
        unsigned int v = (*(unsigned short *)(moby + 0x36) | 0x8000) & 0x87FF;
        *(unsigned short *)(moby + 0x36) = v;
        if (value == 10)
            *(unsigned short *)(moby + 0x36) = v | 0x5000;
        else
            *(unsigned short *)(moby + 0x36) = v | (value << 11);
    }
}
