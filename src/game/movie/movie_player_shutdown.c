#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xB0];
    s32 dma_handler_id;
} VideoDecoder;

extern s32 movie_read_buffer;
extern s32 movie_frame_queue;
extern s32 movie_decode_thread_id;
extern VideoDecoder *video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_file;
extern u8 game_vsync_callback[];

extern void read_buffer_delete(s32);
extern void vo_buf_delete(s32);
extern void terminate_thread(s32);
extern void delete_thread(s32);
extern s32 disable_dmac_safe(s32);
extern void remove_dmac_handler(s32, s32);
extern void sceGsSyncVCallback(u8 *);
extern void video_dec_delete(VideoDecoder *);
extern void audio_decoder_destroy(s32);
extern void movie_file_close(s32);

/* Shuts the movie player down: stops the streams, ends the decode thread, removes the handlers
   and destroys the decoders. */
void movie_player_shutdown(void) {
    read_buffer_delete(movie_read_buffer);
    vo_buf_delete(movie_frame_queue);
    terminate_thread(movie_decode_thread_id);
    delete_thread(movie_decode_thread_id);
    disable_dmac_safe(2);
    remove_dmac_handler(2, video_decoder->dma_handler_id);
    sceGsSyncVCallback(game_vsync_callback);
    video_dec_delete(video_decoder);
    audio_decoder_destroy(movie_audio_decoder);
    movie_file_close(movie_file);
    *(u32 *)0x1000E000u &= ~2;
}
