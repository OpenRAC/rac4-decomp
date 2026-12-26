#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_printf(const char *, ...);
extern void flush_cache(s32);
extern s32 sce_cd_get_error(void);
extern s32 snd_cd_read(s32 arg0, s32 arg1, s32 arg2, void *arg3);
extern s32 snd_cd_sync(s32 arg0);
s32 movie_read_pending = 0;
extern char str_cderror_sync_read[];
extern char str_cderror_start_read[];

/* Reads the next part of the movie from disc without blocking. One call starts the read and
   returns 0; a later one returns the byte count once the read has finished, and advances the
   file's sector. */
s32 movie_file_read(s32 *file, s32 dest, s32 size) {
    u8 read_mode[4];
    s32 sectors;
    s32 bytes_read;

    bytes_read = 0;
    if (movie_read_pending != 0) {
        flush_cache(2);
        if (snd_cd_sync(1) == 0) {
            movie_read_pending = 0;
            if (sce_cd_get_error() == 0) {
                sectors = size >> 11;
                bytes_read = sectors << 11;
                file[2] += sectors;
            } else {
                libc_printf(str_cderror_sync_read);
            }
        }
        goto end;
    } else {
        read_mode[0] = 100;
        read_mode[1] = 0;
        read_mode[2] = 0;
        snd_cd_sync(0);
        if (snd_cd_read(file[2], size >> 11, dest, read_mode) != 0) {
            movie_read_pending = 1;
        } else {
            libc_printf(str_cderror_start_read);
        }
        bytes_read = 0;
    }
end:
    return bytes_read;
}
