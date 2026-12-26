#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern u8 streamed_bank_state_full[];
extern s32 vram_layout[];
extern u8 disc_file_table[];
extern s32 packet_buffer_index;
extern s32 packet_buffers[];
extern void packet_wait_flags(s32);
extern void disc_read_wait_update_streams(s32);
extern void disc_read_wait(s32);
extern s32 disc_read_blocking(s32, s32, s32, s32, s32, s32, s32);
extern void texture_bundle_upload(s32, s32, s32, void *, void *);
/* Loads texture set `set_id` of the second streamed group from disc and uploads it to GS memory,
   unless it is already the one loaded. */
void func_00462160(s32 set_id)
{
    u8 *state = streamed_bank_state_full;
    if (*(s32 *)(state + 0x58) != set_id) {
        s32 buffer;
        u8 *e;
        s32 g;
        *(s32 *)(state + 0x58) = set_id;
        packet_wait_flags(1);
        buffer = packet_buffers[1 - packet_buffer_index];
        disc_read_wait_update_streams(1);
        disc_read_wait(1);
        e = disc_file_table + set_id * 8;
        disc_read_blocking(0, buffer, *(s32 *)(disc_file_table + set_id * 8 + 0xB50) + *(s32 *)(disc_file_table + 0x9AC), *(s32 *)(disc_file_table + set_id * 8 + 0xB54), 0, 0, 0);
        g = vram_layout[9];
        texture_bundle_upload(vram_layout[15], g, buffer, state + 0x5C, state + 0x60);
    }
}
