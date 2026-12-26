#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void snd_queue_command_06_no_callback(s32 arg0);
extern void snd_send_sync_command_4a(void);
extern void snd_bank_load_by_loc(s32, s32, void *, u64);
extern void disc_read_store_bank_handle();
extern u8 disc_file_table_short[];
extern u8 sound_system_short[];

/* Stops the current sound stream and starts loading the one named by the first word of the
   record from the table; the handle is written by the completion callback. Returns 1. */
s32 disc_read_bank_start(s32 *step) {
    u8 *sound_state;
    u8 *base;
    s32 (*table)[2];
    s32 t0;

    sound_state = sound_system_short;
    snd_queue_command_06_no_callback(*(s32 *)(sound_state + 0x9C));
    snd_send_sync_command_4a();
    *(u8 **)(step + 1) = sound_state + 0x9C;
    *(u32 *)(sound_state + 0x9C) = 0xFFFFFFFFU;
    base = disc_file_table_short;
    base += 0x8000;
    t0 = *(s32 *)(base + 0x4BB4);
    table = (s32 (*)[2])(base + 0x5410);
    snd_bank_load_by_loc(table[step[0]][0] + t0, 0, (void *)disc_read_store_bank_handle, (u64)((u64)((s64)(s32)step << 0x20) >> 0x20));
    return 1;
}
