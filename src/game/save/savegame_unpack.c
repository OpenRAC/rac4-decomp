#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 type, size, offset, state;
} Descriptor;
extern Descriptor save_common_sections[], save_repeated_sections[];
extern s32 save_block_size(const Descriptor *);
extern s32 save_section_unpack(const u8 *, const u8 *, s32, Descriptor *);
extern void func_004694B0(void);
/* Unpacks a save image into the game state: checks its two block sizes, then loads the common
   block and the 15 repeated blocks. */
void savegame_unpack(const u8 *image)
{
    s32 common_size = save_block_size(save_common_sections);
    s32 block_size = save_block_size(save_repeated_sections);
    s32 index;
    const u8 *next;
    s32 stored_size = *(const s32 *)image;
    if (stored_size == common_size && *(const s32 *)(image + 4) == block_size) {
        image += 8;
        next = image + stored_size;
        save_section_unpack(image, next, 0, save_common_sections);
        image = next;
        index = 0;
        do {
            const u8 *end = image + block_size;
            save_section_unpack(image, end, index, save_repeated_sections);
            index++;
            image = end;
        } while (index < 15);
        func_004694B0();
    }
}
