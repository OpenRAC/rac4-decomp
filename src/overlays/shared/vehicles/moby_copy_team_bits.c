#include "common.h"
#include "names/levels.h"

/* Copies the flag bits 11-15 at +0x36 from source to object: all are cleared when the source's
   top bit is clear. */
void moby_copy_team_bits(u8 *object, const u8 *source)
{
    u16 *flags = (u16 *)(object + 0x36);
    if ((*(const u16 *)(source + 0x36) & 0x8000) == 0) {
        *flags &= 0x7FF;
        return;
    }
    *flags = (*flags | 0x8000) & 0x87FF;
    *flags |= *(const u16 *)(source + 0x36) & 0x7800;
}
