#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 flags;
    s16 pending[2];
    u8 pad8[0xC];
    struct {
        s32 state;
        u8 rest[0xC];
    } slots[3];
} StreamState;

typedef struct {
    u8 pad0[0x64C];
    s32 f64C;
    u8 pad650[0x40];
    s32 f690;
    s32 bank_sector_count;
} DiscToc;

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    s32 disc_sector;
    u8 pad14[0x4C];
    s32 bank_bytes;
    s32 f64;
    s32 buffer_size;
    void *records;
    s32 f70;
    u8 pad74[0xC];
} StreamInitRequest;

extern StreamState sound_bank_stream_state;
extern u8 sound_bank_stream_records[];
extern DiscToc disc_file_table;
extern void fill_words(void *, s32, s32);
extern s32 func_00163958(void);
extern void flush_cache(s32);
extern s32 snd_send_sync_command_68(u32, s32, s32, void *);
extern void dcache_invalidate_range(void *, void *);

/* Resets the streaming state at `sound_bank_stream_state` and asks the sound driver to set it up with a
   0xC000-byte buffer. Returns 1 on success and marks the state ready, else 0. */
s32 sound_bank_stream_init(void)
{
    StreamInitRequest request;
    s32 i;
    StreamState *state = &sound_bank_stream_state;

    fill_words(&sound_bank_stream_state, 0, 0x44);
    sound_bank_stream_state.pending[0] = -1;
    sound_bank_stream_state.pending[1] = -1;
    /* Put the slot index in bits 8-11 of its control word. */
    for (i = 0; i < 3; i++) {
        s32 *word = (s32 *)((u8 *)state + i * sizeof(state->slots[0]) + 0x14);
        *word = (*word & ~0xF00) | ((i & 0xF) << 8);
    }

    request.f64 = func_00163958();
    request.bank_bytes = disc_file_table.bank_sector_count << 11;
    request.disc_sector = disc_file_table.f690 + disc_file_table.f64C;
    request.buffer_size = 0xC000;
    request.f70 = 3;
    request.f0 = 0;
    request.records = sound_bank_stream_records;
    flush_cache(0);
    if (snd_send_sync_command_68(0xBFE87362, 10, sizeof(request), &request) != 1)
        return 0;

    dcache_invalidate_range(sound_bank_stream_records, sound_bank_stream_records + 0x247);
    sound_bank_stream_state.flags |= 1;
    return 1;
}
