/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004BE078. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32 *);

s32 dnas_word_xor_rotr13_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    s32 word;

    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            word = *(s32 *)cursor ^ 0x9F8ED17;
            *(s32 *)cursor = ((word >> 13) & 0x7FFFF) | (((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}
