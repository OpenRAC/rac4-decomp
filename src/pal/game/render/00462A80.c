#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Ent {
    s32 off;
    s32 size;
} Ent;

typedef struct Table {
    u8 pad0[0x9AC];
    s32 x9AC;
    u8 pad9B0[0x140];
    Ent groupA[12];
    Ent groupB[8];
    Ent groupC[8];
} Table;

extern u8 streamed_bank_state_full[];
extern s32 vram_layout_pal[];
extern s32 packet_buffers[];
extern s32 packet_buffer_index;
extern Table disc_file_table_pal;
extern void packet_wait_flags(s32);
extern void disc_read_wait_update_streams(s32);
extern void disc_read_wait(s32);
extern s32 disc_read_blocking_pal(s32, s32, s32, s32, s32, s32, s32);
extern void texture_bundle_upload(s32, s32, s32, void *, void *);

// Selects entry id of one group in the table at `disc_file_table_pal` (the three twins
// 004628C0, 004629A0 and 00462A80 each handle one group). Does nothing if it
// is already selected; otherwise records it and passes its data to
// `disc_read_blocking_pal` and `texture_bundle_upload`.
void func_00462A80(s32 id)
{
    u8 *t;
    s32 buf;

    t = streamed_bank_state_full;
    if (*(s32 *)(t + 0x70) == id) {
        return;
    }
    *(s32 *)(t + 0x70) = id;
    packet_wait_flags(1);
    buf = packet_buffers[1 - packet_buffer_index];
    disc_read_wait_update_streams(1);
    disc_read_wait(1);
    disc_read_blocking_pal(0, buf, disc_file_table_pal.groupC[id].off + disc_file_table_pal.x9AC, disc_file_table_pal.groupC[id].size, 0, 0, 0);
    texture_bundle_upload(vram_layout_pal[16], vram_layout_pal[10], buf, t + 0x74, t + 0x78);
}
