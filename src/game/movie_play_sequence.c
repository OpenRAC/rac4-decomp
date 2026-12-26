/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 first;
    s32 second;
} Extent;

typedef struct {
    s32 f0;
    s32 base;
    Extent entries[1];
} DiscTable;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x40];
    s32 subtitles;
} LevelLoadState;

typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 count;
    u8 f64;
} MovieQueue;

typedef struct {
    u64 key;
    s32 f8;
    s32 fC;
} CacheEntry;

extern s32 audio_group_fade_levels[];
extern s32 D_00221E00;
extern s32 movie_data_size;
extern Extent *movie_subtitle_file_entry;
extern s32 movie_language;
extern s32 D_00221E10;
extern s32 packet_buffer_size;
extern s32 cutscene_skip_flags;
extern s32 pending_game_state;
extern u8 disc_read_spindle_control;
extern s32 memory_layout[];
extern MovieQueue popup_queue;
extern s32 memcard_state[];
extern u8 game_settings[];
extern DiscTable disc_file_table;
extern LevelLoadState level_load_state;
extern CacheEntry texture_cache_entries[];

extern void fill_words(void *, s32, s32);
extern void popup_queue_flush(MovieQueue *);
extern s32 game_state_request_previous(s32, s32);
extern void packet_wait_flags(s32);
extern void font_refresh_textures(void);
extern void packet_buffer_send(void);
extern void flush_cache(s32);
extern void audio_stop_all(s32);
extern void memcard_update(void);
extern s32 snd_cd_sync(s32);
extern s32 snd_cd_read(s32, s32, s32, void *);
extern void movie_buffers_init(s32, s32, s32, s32, s32, s32);
extern s32 movie_buffer_alloc(s32, s32);
extern s32 movie_play_with_buffers(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_004E2AF8(s32);
extern s32 popup_queue_pop(MovieQueue *, s32 *, s32 *);
extern void sceGsSyncVCallback(void (*)(void));
extern void vblank_count_handler(void);
extern void graphics_wait_paths_idle(s32, s32);
extern void view_instance_lists_reset(void);
extern void joint_pool_update_poses(void);
extern void dma_buffer_reset(void);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern void asset_cache_queue_pending(void);

/* Plays the movie that is set up and every one that should follow it. The three pairs replace the
 * play, stream and work buffers and their sizes when they are given. */
void movie_play_sequence(s32 playBuffer, s32 playSize, s32 streamBuffer, s32 streamSize, s32 workBuffer, s32 workSize) {
    u8 readMode[16];
    s32 nextMovie;
    s32 nextFlag;
    s32 buffer;
    s32 size;
    s32 stream;
    s32 streamLength;
    s32 work;
    s32 workLength;
    s32 subtitles;
    s32 result;
    s32 quit;
    s32 index;
    u8 *options;

    fill_words(audio_group_fade_levels, 0x400, 0x18);
    if (movie_data_size == 0) {
        popup_queue_flush(&popup_queue);
        game_state_request_previous(0, 0);
        return;
    }
    buffer = memory_layout[5];
    size = 0xF8000;
    stream = memory_layout[6];
    streamLength = 0xC0000;
    work = memory_layout[3];
    workLength = packet_buffer_size << 1;
    if (playBuffer != 0) {
        buffer = playBuffer;
        size = playSize;
    }
    if (streamBuffer != 0) {
        stream = streamBuffer;
        streamLength = streamSize;
    }
    if (workBuffer != 0) {
        work = workBuffer;
        workLength = workSize;
    }
    subtitles = memory_layout[5] + 0xF8000;
    packet_wait_flags(1);
    font_refresh_textures();
    packet_buffer_send();
    packet_wait_flags(1);
    flush_cache(0);
    audio_stop_all(1);
    while (memcard_state[0x1C4 / 4] >= 3 || memcard_state[0x1CC / 4] >= 0) {
        memcard_update();
    }
    nextFlag = -1;
    nextMovie = 0;
    quit = 0;
    do {
        if (movie_subtitle_file_entry != 0 && movie_subtitle_file_entry->first != 0) {
            readMode[0] = 100;
            readMode[1] = disc_read_spindle_control;
            readMode[2] = 0;
            snd_cd_sync(0);
            snd_cd_read(movie_subtitle_file_entry->first + disc_file_table.base, 16, subtitles, readMode);
            snd_cd_sync(0);
            level_load_state.subtitles = subtitles;
        } else {
            level_load_state.subtitles = 0;
        }
        level_load_state.f74 = 0;
        movie_buffers_init(buffer, size, stream, streamLength, work, workLength);
        result = movie_play_with_buffers(D_00221E00, movie_data_size, movie_buffer_alloc, movie_language, D_00221E10);
        {
            MovieQueue *queue = &popup_queue;

            s32 cancelled = result == 1;

            if (cancelled) {
                queue->f64 = 1;
            }
            if (result != 0 && !(cutscene_skip_flags & 0x40)) {
                queue->f64 = 1;
                popup_queue_flush(queue);
            }
        }
        if (popup_queue.f0 != 0) {
            switch (++popup_queue.f0) {
            case 2:
                D_00221E10 = 0;
                cutscene_skip_flags = 1;
                index = func_004E2AF8(0);
                break;
            case 3:
                options = game_settings;
                if (options[0xB3] == 0) {
                    D_00221E10 = 1;
                    cutscene_skip_flags = 0;
                    index = func_004E2AF8(1);
                } else {
                    D_00221E10 = 0;
                    cutscene_skip_flags = 1;
                    index = func_004E2AF8(0);
                }
                popup_queue.f0 = 1;
                break;
            default:
                D_00221E10 = 0;
                cutscene_skip_flags = 1;
                index = func_004E2AF8(0);
                popup_queue.f0 = 1;
                break;
            }
            movie_subtitle_file_entry = &disc_file_table.entries[index * 2];
            D_00221E00 = disc_file_table.entries[index * 2 + 1].first + disc_file_table.base;
            movie_data_size = disc_file_table.entries[index * 2 + 1].second;
        } else if (popup_queue.count == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&popup_queue, &nextMovie, &nextFlag);
            if (nextFlag == 0) {
                D_00221E10 = nextMovie == 0x18;
                index = func_004E2AF8(nextMovie);
                movie_subtitle_file_entry = &disc_file_table.entries[index * 2];
                D_00221E00 = disc_file_table.entries[index * 2 + 1].first + disc_file_table.base;
                movie_data_size = disc_file_table.entries[index * 2 + 1].second;
            } else if (nextFlag == 1) {
                quit = 1;
            }
        }
    } while (!quit);
    snd_cd_sync(0);
    sceGsSyncVCallback(vblank_count_handler);
    graphics_wait_paths_idle(0, 0);
    view_instance_lists_reset();
    texture_cache_entries[1].key = 0;
    joint_pool_update_poses();
    dma_buffer_reset();
    if (result == 0 && nextFlag == 1) {
        game_state_request(2, 2, nextMovie, 0, 0);
    } else {
        game_state_request_previous(0, 0);
        if (pending_game_state == 3) {
            asset_cache_queue_pending();
        }
    }
}
