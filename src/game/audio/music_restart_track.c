#include "common.h"
#include "names/core.h"
#include "names/game.h"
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
extern void music_restart_result_callback(void);

/* Restarts music track `arg0` on the idle music channel with the given flags and volume; does
   nothing for a negative track or one without a disc location. */
void music_restart_track(s32 track, s32 flags, s32 volume) {
    u8 *stream;
    DiscToc *toc;
    s32 offset;
    s64 start;
    s64 end;

    if (track >= 0) {
        stream = (u8 *)music_state_short;
        if (*(s32 *)(stream + 0x44) == 0) {
            toc = disc_file_table_short;
            offset = toc->music_tracks[track].sector_offset;
            if (offset != 0) {
                *(u32 *)(stream + 0x44) = 0xFFFFFFFFu;
                *(s16 *)(stream + 0x4E) = 1;
                *(s32 *)(stream + 0x58) = 10;
                *(s32 *)(stream + 0x5C) = 0xBB80;
                *(s16 *)(stream + 0x4C) = flags;
                *(s16 *)(stream + 0x48) = track;
                *(s16 *)(stream + 0x4A) = volume;
                *(s16 *)(stream + 0x54) = 0;
                start = offset + toc->music_base_sector;
                end = toc->music_tracks[track + 1].sector_offset + toc->music_base_sector;
                snd_queue_command_2c(start, end, 0, 0, (s16)volume, 0, 1, 0, 0, 0, (s32)music_restart_result_callback, (s64)(u32)(stream + 0x44));
            }
        }
    }
}
