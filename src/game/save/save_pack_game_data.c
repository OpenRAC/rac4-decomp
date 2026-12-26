#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 type, size, offset, state;
} Descriptor;
extern Descriptor save_common_sections[], save_repeated_sections[];
extern s32 save_block_size(const Descriptor *);
extern s32 save_section_pack(u8 *, s32, const Descriptor *);

/* Writes a save image to dst: the packed sizes of the common and repeated section tables, the
   common sections, then the repeated sections 15 times over. */
void save_pack_game_data(u8 *dst)
{
    s32 i;
    *(s32 *)dst = save_block_size(save_common_sections);
    *(s32 *)(dst + 4) = save_block_size(save_repeated_sections);
    dst += 8;
    dst += save_section_pack(dst, 0, save_common_sections);
    for (i = 0; i < 15; i++) {
        dst += save_section_pack(dst, i, save_repeated_sections);
    }
}
