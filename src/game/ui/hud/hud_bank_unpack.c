#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 file_decompress_from_disc_buffer();
extern s32 level_core_data_short;
extern s32 hud_bank_header_pointer[];

/* Unpacks HUD bank `bank` from the loaded archive into `dest` (rounded up to 16 bytes, skipped
   when that is zero) and clears the header's entry for the bank. */
void hud_bank_unpack(s32 bank, s32 dest) {
    s32 aligned_dest;
    s32 archive;
    s32 entry;

    aligned_dest = (dest + 0xF) & 0xFFFFFFF0;
    if (aligned_dest != 0) {
        archive = level_core_data_short;
        entry = bank + 1;
        file_decompress_from_disc_buffer(*(s32 *)(archive + (entry << 3) + 0x20) + archive, aligned_dest);
    }
    *(s32 *)(hud_bank_header_pointer[0] + (bank << 2) + 0x74) = 0;
}
