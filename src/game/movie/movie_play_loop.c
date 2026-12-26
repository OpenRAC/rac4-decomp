#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
    s32 pressed;
} Pad;

typedef struct {
    u8 pad0000[0x2F00];
    Pad *pad;
} Player;

extern Player *hero_list[];
extern Pad *first_player_pad;
extern volatile s32 D_00221EEC; /* volatile: the vertical blank handler counts it */
extern s32 cutscene_skip_flags;
extern s32 video_decoder;
extern s32 movie_audio_decoder;
extern s32 movie_frame_queue;

extern s32 video_dec_get_state(void *);
extern void pad_update_all(void);
extern void audio_decoder_start(s32);
extern void video_dec_abort(s32);
extern s32 read_buffer_begin_put(u8 *, void **);
extern s32 movie_file_read(s32 *, void *, s32);
extern void read_buffer_end_put(u8 *, s32);
extern void movie_thread_yield(void);
extern s32 read_buf_begin_get(u8 *, u8 **);
extern s32 mpeg_demux_pss_ring(void *, u8 *, s32, u8 *, s32);
extern void read_buf_end_get(u8 *, s32);
extern void movie_audio_send(void);
extern s32 vo_buf_is_full(s32);
extern s32 movie_audio_is_ready(void);
extern void movie_display_start(s32);
extern s32 video_dec_flush(void *);
extern s32 video_dec_is_flushed(void *);
extern void movie_display_stop(void);
extern void audio_decoder_reset(s32);

/* Plays a movie: feeds the file to the decoders and handles skipping; returns whether it was skipped. */
s32 movie_play_loop(void *videoDecoder, u8 *readBuffer, s32 *movieFile)
{
    void *putPtr;
    u8 *getPtr;
    s32 displayStarted = 0;
    s32 skipped = 0;
    u8 *bp = readBuffer + 0x50000;
    s32 audioStarted = 0;
    s32 canSkip = 0;
    s32 bytesLeft = *movieFile;
    s32 bytesToRead = bytesLeft;
    s32 skipRequested;
    s32 putSpace;
    s32 getSize;
    s32 count;
    s32 held;
    s32 pressed;
    s32 i;
    s32 *buffer;

    D_00221EEC = 0;
    while (bytesLeft >= 5 && video_dec_get_state(videoDecoder) != 3) {
        pad_update_all();
        /* FAKEMATCH: the address is taken here only because its insn moves `skipRequested = 0` behind it in sched1: that shortens
         * skipRequested's life, and global-alloc gives it $s2 before videoDecoder, as on the disc. */
        buffer = &movie_frame_queue;
        held = 0;
        pressed = 0;
        skipRequested = 0;
        {
            Player *player = hero_list[0];

            for (i = 0; i < 10; player = hero_list[++i]) {
                if (player != 0) {
                    Pad *pad = player->pad;

                    if (pad != 0) {
                        held |= pad->held;
                        pressed |= pad->pressed;
                    }
                }
            }
        }
        held |= first_player_pad->held;
        pressed |= first_player_pad->pressed;
        if (held == 0) {
            if (audioStarted) {
                if (displayStarted)
                    canSkip = 1;
            }
        }
        if (canSkip) {
            skipRequested = !(cutscene_skip_flags & 0x80) && (cutscene_skip_flags & ~0xC0) != 2 && (pressed & 0x800);
        }
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        if (skipRequested && !skipped) {
            skipped = 1;
            video_dec_abort(video_decoder);
        }
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        putSpace = read_buffer_begin_put(readBuffer, &putPtr);
        if (bytesToRead > 0 && putSpace > 0xFFFF) {
            count = movie_file_read(movieFile, putPtr, 0x10000);
            bytesToRead -= count;
            read_buffer_end_put(readBuffer, count);
        }
        movie_thread_yield();
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        getSize = read_buf_begin_get(readBuffer, &getPtr);
        if (getSize > 0) {
            count = mpeg_demux_pss_ring(videoDecoder, getPtr, getSize, readBuffer, *(s32 *)(bp + 8));
            bytesLeft -= count;
            read_buf_end_get(readBuffer, count);
        }
        movie_audio_send();
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            audio_decoder_start(movie_audio_decoder);
        }
        if (!displayStarted && vo_buf_is_full(*buffer) && movie_audio_is_ready()) {
            movie_display_start(1);
            displayStarted = 1;
        }
    }
    while (video_dec_flush(videoDecoder) == 0) {
        movie_audio_send();
        movie_thread_yield();
    }
    while (video_dec_is_flushed(videoDecoder) == 0 && video_dec_get_state(videoDecoder) != 3) {
        movie_audio_send();
        movie_thread_yield();
    }
    movie_display_stop();
    audio_decoder_reset(movie_audio_decoder);
    return skipped;
}
