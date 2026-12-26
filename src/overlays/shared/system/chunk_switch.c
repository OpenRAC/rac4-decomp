#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 current_chunk;
    s32 second_part_data;
    s32 first_part_data;
    s32 fC;
    s32 f10;
} ChunkState;

typedef struct {
    s32 off;
    s32 len;
} Entry1C;

typedef struct {
    u8 pad0[0xCBB4];
    s32 fCBB4;
    u8 padCBB8[0x20];
    Entry1C chunk_files[8];
} DiscFileTable;

typedef struct {
    u8 pad0[0x36];
    u16 f36;
    u8 pad38[0x8];
} Tfrag;

extern ChunkState chunk_state;
extern f32 view_black_fade;
extern s32 dma_packet_buffer_index;
extern s32 *dma_packet_buffers[];
extern s32 game_state;
extern s32 *dma_packet_ptr;
extern s32 chunk_switched;
extern s32 is_multiplayer;
extern DiscFileTable disc_file_table;
extern u8 *tfrags;
extern s32 tfrag_count;

extern void sound_set_reverb_level(s32, s32, s32, s32, s32);
extern void audio_stop_all(s32);
extern void screen_fade_to_black(s32, s32);
extern void packet_wait_flags(s32);
extern void point_light_flush_lists_level(void);
extern void voice_headset_update(void);
extern void net_update(void);
extern void disc_read_wait(s32);
extern void disc_read_blocking(s32, s32 *, s32, s32, s32, s32, s32);
extern s32 file_decompress_from_disc_buffer(u8 *, s32);
extern void font_bank_relocate(s32, s32);
extern void func_L00_005CF0D0(s32);
extern void func_004FE4A0(void);
extern void tfrag_apply_lighting(void *);
extern void func_004FE4D8(void);
extern void view_instance_lists_reset(void);
extern void func_L00_005CF440(void);
extern void chunk_visibility_update(s32);
extern void music_restart_track(s32, s32, s32);
extern void sound_instances_set_enabled(s32);
extern s32 game_state_is_pending(s32);
extern void func_00489458(s32);

/* Switches to another chunk: loads its data from disc, installs both parts, resets the mobys'
   draw slots, updates instance visibility and restarts the music track. Does nothing when
   already there. */
void chunk_switch(s32 chunk, s32 music_track) {
    s32 *load_buffer;
    s32 i;
    s32 j;

    if (chunk_state.current_chunk == chunk) {
        return;
    }

    sound_set_reverb_level(0, 0, 0, 0, 0);
    audio_stop_all(1);

    if (view_black_fade >= 0.75f) {
        screen_fade_to_black(2, 0);
    } else {
        packet_wait_flags(1);
    }

    dma_packet_ptr = dma_packet_buffers[dma_packet_buffer_index];
    if (game_state == 0) {
        chunk_switched = 1;
    }

    chunk_state.current_chunk = chunk;
    load_buffer = dma_packet_buffers[0];
    point_light_flush_lists_level();

    if (is_multiplayer == 1) {
        voice_headset_update();
        net_update();
    }

    disc_read_wait(1);
    disc_read_blocking(0, load_buffer, disc_file_table.chunk_files[chunk].off + disc_file_table.fCBB4, disc_file_table.chunk_files[chunk].len, 0, 0, 0);

    { u8 *p0 = (u8 *)load_buffer + load_buffer[0]; u8 *p1 = (u8 *)load_buffer + load_buffer[1]; file_decompress_from_disc_buffer(p0, chunk_state.first_part_data); file_decompress_from_disc_buffer(p1, chunk_state.second_part_data); }

    if (is_multiplayer == 1) {
        voice_headset_update();
        net_update();
    }

    font_bank_relocate(chunk_state.first_part_data, chunk_state.f10);
    func_L00_005CF0D0(chunk_state.second_part_data);

    for (j = 0; j < tfrag_count; j++) {
        *(u16 *)((j << 6) + (u32)tfrags + 0x36) = 0xFFFF;
    }

    i = 0;
    while (i < tfrag_count) {
        u16 *p = (u16 *)0x70003000u;
        s32 cnt = 0;
        while (cnt < 0x3FF && i < tfrag_count) {
            *p++ = i;
            cnt++;
            i++;
        }
        *p = 0xFFFF;
        func_004FE4A0();
        tfrag_apply_lighting((void *)0x70003000u);
        func_004FE4D8();
    }

    view_instance_lists_reset();
    func_L00_005CF440();
    chunk_visibility_update(chunk);
    music_restart_track(music_track, 1, 0x400);
    sound_instances_set_enabled(1);
    if (game_state_is_pending(2) != 0) {
        func_00489458(0);
    }
}
