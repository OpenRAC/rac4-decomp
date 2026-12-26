#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 sector_offset;
    s32 f4;
} MusicTrackLocation;

typedef struct {
    u8 pad0[0xD81C];
    s32 music_base_sector;
    MusicTrackLocation music_tracks[1];
} DiscToc;

extern void snd_queue_command_2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s64 arg11);
extern DiscToc disc_file_table_short[];
extern s32 music_state_short[];
extern s32 is_online_game;
extern void music_primary_replace_callback(void);

/* Queues the next part of a music track behind the stream that is playing, using the track's
   second pair of locations (swapped in one of two modes), so that it continues without a gap. */
void music_queue_next_part(s32 track, s32 flags, s32 volume) {
    u8 *stream = (u8 *)music_state_short;
    u8 *p;
    DiscToc *toc;
    u32 handle;
    s32 offset;
    s64 start;
    s64 end;

    if (*(s16 *)(stream + 0x4E) != 9) {
        handle = *(u32 *)(stream + 0x44);
        if (handle != 0 && handle != 0xFFFFFFFFu) {
            toc = disc_file_table_short;
            offset = toc->music_tracks[track + 1].sector_offset;
            if (offset != 0) {
                *(s16 *)(stream + 0x4E) = 9;
                *(s16 *)(stream + 0x4A) = volume;
                *(s32 *)(stream + 0x58) = 10;
                *(s32 *)(stream + 0x5C) = 0xBB80;
                *(s16 *)(stream + 0x48) = track;
                *(s16 *)(stream + 0x4C) = flags;
                *(s16 *)(stream + 0x54) = 0;
                if (is_online_game == 1) {
                    start = offset + toc->music_base_sector;
                    end = toc->music_tracks[track].sector_offset + toc->music_base_sector;
                } else {
                    end = toc->music_tracks[track + 2].sector_offset + toc->music_base_sector;
                    start = toc->music_tracks[track + 3].sector_offset + toc->music_base_sector;
                }
                p = (u8 *)music_state_short;
                snd_queue_command_2c(start, end, 0, 0, *(s16 *)(p + 0x4A), 0, 1, handle, 0, (flags & 1) * 4, (s32)music_primary_replace_callback, (s64)(u32)(p + 0x44));
            }
        }
    }
}
