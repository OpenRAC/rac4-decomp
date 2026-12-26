/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"
typedef struct { s16 class_id; u8 count, first_bit; s32 moby_index; u8 pad[28]; } SpawnEntry;
typedef struct { u8 pad[0x50]; SpawnEntry slots[8]; s32 group; u32 valid_bits, done_bits; } SpawnWave;
/* Returns 1 when the entry has nothing left to spawn: it is out of range or empty, or all of its
   bits are already set in the wave's done mask (also 1 when its bits are outside the valid
   mask). */
s32 spawn_wave_entry_is_spent(SpawnWave *wave, s32 entry_index) {
    u32 mask;
    if (!wave || entry_index < 0 || entry_index >= 8) return 1;
    if (wave->slots[entry_index].moby_index != -1)
        mask = 1u << wave->slots[entry_index].first_bit;
    else if (wave->slots[entry_index].class_id != -1)
        mask = (1u << (wave->slots[entry_index].first_bit + wave->slots[entry_index].count)) - (1u << wave->slots[entry_index].first_bit);
    else return 1;
    if ((mask & wave->valid_bits) == mask) return (mask & wave->done_bits) == mask;
    return 1;
}
