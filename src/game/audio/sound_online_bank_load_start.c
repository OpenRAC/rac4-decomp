#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 snd_send_sync_command_4a();
extern void snd_bank_load_by_loc(s32, s32, void (*)(s32, s64), u64);
extern void snd_store_result_callback(s32, s64);
extern s32 disc_file_table[];
extern u32 sound_system[];

/* Waits for the synchronous sound command 0x4A, marks a result slot as pending (-1) and starts
   an asynchronous sound request whose result goes into that slot. */
void sound_online_bank_load_start(void)
{
    s32 *p;

    snd_send_sync_command_4a();
    p = disc_file_table;
    p += 0x2000;
    sound_system[39] = 0xFFFFFFFFu;
    snd_bank_load_by_loc(p[0x12F4] + p[0x12ED], 0, snd_store_result_callback,
                  (u64)(u32)&sound_system[39]);
}
