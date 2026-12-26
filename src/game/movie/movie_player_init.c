#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 movie_video_out_data_short;
extern s32 movie_video_out_tags_short;
extern s32 movie_frame_queue_short;
extern s32 movie_video_dma_tags_short;
extern s32 movie_video_input_data_short;
extern s32 movie_read_buffer_short;
extern s32 movie_audio_buffer_short;
s32 D_221EC4 = 0;
extern s32 movie_decode_thread_stack_short;
extern s32 D_221ECC;
extern s32 movie_file_short;
extern s32 video_decoder_short;
extern s32 movie_audio_decoder_short;
s32 movie_decode_thread_id_short = 0;
extern u8 program_global_pointer_short[1];
extern void read_buffer_init();
extern void mpeg_init();
extern s32 video_dec_create(s32, s32, s32, s32, s32, s32, s32, s32);
extern void audio_decoder_create();
extern void video_dec_add_stream_callback();
extern void movie_video_callback();
extern void movie_audio_callback();
extern void vo_buf_create();
extern void video_dec_thread();
extern s32 thread_get_current_priority();
extern s32 create_thread();
extern void start_thread_clean_context();
extern void movie_file_open();
extern void sceGsSyncVCallback();
extern void movie_frame_upload_vblank_handler();
extern s32 add_dmac_handler();
extern void movie_vblank_handler();
extern void enable_dmac_safe();

typedef struct { s32 f0; void *entry; s32 stack; s32 stack_size; void *global_pointer; s32 priority; s32 f18; s32 f1C; s32 f20; s32 pad[3]; } ThreadParams;

/* Sets up the movie player: enables DMA, creates the video and audio decoders and their buffers,
   registers the stream callbacks, starts the decode thread and installs the vertical blank and
   DMA handlers. */
void movie_player_init(s32 file_sector, s32 file_size, s32 audio_channel) {
    ThreadParams thread_params;
    s32 id;
    *(volatile u32 *)0x1000E000 |= 3;
    *(volatile u32 *)0x1000E010 = 4;
    read_buffer_init(movie_read_buffer_short);
    mpeg_init();
    video_dec_create(video_decoder_short, movie_video_input_data_short, 0xEC800, D_221EC4, movie_video_dma_tags_short, 0x100, D_221ECC, 0x200);
    audio_decoder_create(movie_audio_decoder_short, movie_audio_buffer_short, 0xC000, 3);
    video_dec_add_stream_callback(video_decoder_short, 0, 0, movie_video_callback, movie_read_buffer_short);
    video_dec_add_stream_callback(video_decoder_short, 3, audio_channel, movie_audio_callback, movie_read_buffer_short);
    vo_buf_create(movie_frame_queue_short, (movie_video_out_data_short & 0xFFFFFFF) | 0x20000000, movie_video_out_tags_short, 2);
    thread_params.entry = video_dec_thread;
    thread_params.stack = movie_decode_thread_stack_short;
    thread_params.stack_size = 0x4000;
    thread_params.priority = thread_get_current_priority();
    thread_params.global_pointer = program_global_pointer_short;
    thread_params.f20 = 0;
    id = create_thread(&thread_params);
    movie_decode_thread_id_short = id;
    start_thread_clean_context(id, video_decoder_short);
    movie_file_open(movie_file_short, file_sector, file_size);
    sceGsSyncVCallback(movie_frame_upload_vblank_handler);
    id = add_dmac_handler(2, movie_vblank_handler, 0);
    *(s32 *)(video_decoder_short + 0xB0) = id;
    enable_dmac_safe(2);
}
