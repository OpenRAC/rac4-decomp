#include "common.h"
#include "names/level_41.h"
#include "names/resident_data.h"

extern u8 mp_level_bit_clear_record_ids[];
extern u8 D_1F1408[];
extern s32 current_level;
typedef struct { u32 record_indices[16]; } LevelBitRecords;

// Copies the 64-byte table at `mp_level_bit_clear_record_ids` to the stack, then for each of its 16 words clears bit (`current_level` - 1) % 20 in the 12-byte record at D_1F1408 + word * 12.
void func_L41_0061F7F0(void) {
    LevelBitRecords blk;
    s32 i;

    blk = *(LevelBitRecords *)mp_level_bit_clear_record_ids;
    for (i = 0; i < 16; i++) {
        s32 rem = (current_level - 1) % 20;
        *(u32 *)(D_1F1408 + blk.record_indices[i] * 12) &= ~(1 << rem);
    }
}
