#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 save_block_size(s32 *arg0);
extern s32 save_checksum(s32 arg0, s32 arg1);
extern s32 save_common_sections[];

// Returns `save_checksum`(data, size) when `save_block_size` on `save_common_sections` is at least size, otherwise 0.
s32 save_checksum_bounded(s32 data, s32 size) {
    s32 result;

    if (save_block_size(save_common_sections) >= size) {
        result = save_checksum(data, size);
    } else {
        result = 0;
    }
    return result;
}
