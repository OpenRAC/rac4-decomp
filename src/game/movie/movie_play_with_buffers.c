/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void gfx_build_frame_blit(s32, s32);
extern s32 movie_play_loop(s32, s32, s32);
extern void movie_player_init(s32, s32, s32);
extern void movie_player_shutdown(void);

extern s32 cutscene_skip_flags;
extern s32 movie_frame_queue;
extern s32 movie_video_out_data;
extern s32 movie_video_out_tags;
extern s32 movie_video_dma_tags;
extern s32 movie_video_input_data;
extern s32 movie_read_buffer;
extern s32 movie_audio_buffer;
extern s32 D_00221EC4;
extern s32 movie_decode_thread_stack;
extern s32 D_00221ECC;
extern s32 movie_file;
extern s32 video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_frame_upload_packets[];

/* Allocates all movie buffers with the given allocator, sets up the player, plays the movie and
   shuts the player down. Returns the result of the playback. */
s32 movie_play_with_buffers(s32 file_sector, s32 file_size, s32 (*alloc)(s32, s32), s32 audio_channel, s32 blit_flag)
{
    s32 i;
    s32 skipped;
    s32 flag;

    movie_video_input_data = alloc(0xEC800, 0x40);
    movie_file = alloc(0xC, 0x40);
    movie_frame_queue = alloc(0x14, 0x40);
    movie_audio_decoder = alloc(0x68, 0x40);
    video_decoder = alloc(0xB8, 0x40);
    movie_video_dma_tags = alloc(0x1010, 0x40);
    D_00221ECC = alloc(0x3000, 0x40);
    for (i = 0; i < 2; i++) {
        movie_frame_upload_packets[i] = alloc(0x4000, 0x80);
    }
    movie_decode_thread_stack = alloc(0x4000, 0x40);
    movie_audio_buffer = alloc(0xC000, 0x40);
    movie_read_buffer = alloc(0x5000C, 0x40);
    movie_video_out_tags = alloc(0x4FC80, 0x40);
    D_00221EC4 = alloc(0x80000, 0x40);
    movie_video_out_data = alloc(0x1A0000, 0x40);
    flag = blit_flag != 0;
    gfx_build_frame_blit(flag, flag);
    movie_player_init(file_sector, file_size, audio_channel);
    skipped = movie_play_loop(video_decoder, movie_read_buffer, movie_file);
    movie_player_shutdown();
    cutscene_skip_flags &= ~0x80;
    return skipped;
}
