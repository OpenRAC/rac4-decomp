#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 index;
    u32 *result;
} StreamRequest;

typedef struct {
    s32 offset;
    s32 size;
} StreamAsset;

typedef struct {
    u8 pad0[0xCBB4];
    s32 origin;
    u8 padCBB8[0x858];
    StreamAsset assets[0];
} StreamTable;

typedef void (*StreamCallback)(s32, u64);

extern void snd_bank_load_by_loc(s32, s32, StreamCallback, u64);
extern void snd_queue_command_06_no_callback(s32);
extern void snd_send_sync_command_4a(void);
extern void disc_read_store_bank_handle(s32, u64);
extern StreamTable disc_file_table_pal[];
extern u32 sound_system[];

/* Stops the current sound stream and starts loading the one named by the first word of the
   record from the table; the handle is written by the completion callback. Returns 1. */
s32 disc_read_bank_start(StreamRequest *request) {
    StreamTable *table;
    s32 index;
    s32 origin;

    snd_queue_command_06_no_callback(sound_system[0x27]);
    snd_send_sync_command_4a();
    request->result = &sound_system[0x27];
    sound_system[0x27] = 0xFFFFFFFF;
    table = disc_file_table_pal;
    index = request->index;
    origin = table->origin;
    snd_bank_load_by_loc(table->assets[index].offset + origin, 0, disc_read_store_bank_handle, (u32)request);
    return 1;
}
