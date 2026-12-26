/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/39A6E0.c func_0039E7C8.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 *data;
    s32 size;
    s32 type;
    s32 reserved;
} Block;
extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, s32);
extern u16 save_checksum_bounded(const void *, s32);
/* Packs the sections of a table, taking element index of each, into destination behind an 8-byte
   header of size and checksum. A section of type 0x1770 is written as zeros. Returns the bytes
   written. */
s32 save_section_pack(u8 *destination, s32 index, const Block *blocks)
{
    s32 size = 0;
    u8 *out = destination + 8;
    const Block *block;
    s32 offset;
    const u8 *data;
    if (blocks->data != 0) {
        block = blocks;
        do {
            size += 8;
            offset = index * block->size;
            data = block->data + offset;
            *(s32 *)out = block->type;
            *(s32 *)(out + 4) = block->size;
            out += 8;
            if (block->type == 0x1770) {
                fill_words(out, 0, block->size);
            } else {
                copy_aligned(out, data, block->size);
            }
            out += block->size;
            size += block->size;
            block++;
            out = (u8 *)(((s32)out + 3) & ~3);
            size = (size + 3) & ~3;
        } while (block->data != 0);
    }
    size += 8;
    *(s32 *)(out + 4) = 0;
    *(s32 *)out = -1;
    *(u32 *)(destination + 4) = save_checksum_bounded(destination + 8, size);
    *(s32 *)destination = size;
    return size + 8;
}
