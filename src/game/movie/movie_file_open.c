#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 movie_read_pending = 0;

/* Opens the movie file record: stores its size and start sector, clears the pending-read flag
   and returns 1. */
s32 movie_file_open(void *file, s32 start_sector, s32 size) {
    s32 *words = (s32 *)file;
    movie_read_pending = 0;
    words[2] = start_sector;
    words[0] = size;
    return 1;
}
