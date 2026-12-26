#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

// Looks up the entry at offset 0x4BBC of the table at 0x1CA040 (0x1C2040 + 0x8000),
// hands it to `snd_queue_command_51` together with index 2, then calls `sound_bank_stream_unload_all`.
extern void snd_queue_command_51(s32, s32);
extern void sound_bank_stream_unload_all(void);
extern s32 disc_file_table[];

/* Queues sound command 51 with value 2 and the word at offset 0x32EF of the table at `disc_file_table`,
   then calls `sound_bank_stream_unload_all`. */
void sound_bank_prepare_level_load(void) {
    snd_queue_command_51(2, disc_file_table[0x32EF]);
    sound_bank_stream_unload_all();
}
