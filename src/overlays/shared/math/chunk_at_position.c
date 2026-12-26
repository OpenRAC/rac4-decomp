#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_0042AEC0 (src/levels/shared/L01_0042AE30.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 plane_count;
    u8 pad10[16];
    u8 planes[1][16];
} ChunkState;
extern ChunkState chunk_state;
extern s32 point_in_front_of_plane(s32, void *, void *);
/* Returns the index plus one of the last chunk plane that contains the position, or 0 when none
   does. */
s32 chunk_at_position(s32 position)
{
    s32 i;
    for (i = chunk_state.plane_count - 1; i >= 0; i--) {
        if (point_in_front_of_plane(position, chunk_state.planes[i], chunk_state.planes[i + 2])) {
            return i + 1;
        }
    }
    return 0;
}
