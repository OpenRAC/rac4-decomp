/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed(s32, s32, s32);

s32 dnas_word_rotr19_range(s32 address, s32 end, s32 base, s32 arg3, s32 arg4)
{
    u32 word;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed(address - base, arg3, arg4) > 0) {
            word = *(u32 *)address;
            *(u32 *)address = ((word << 13) & ~0x1FFF) | (word >> 19);
        }
    }
    return 0;
}
