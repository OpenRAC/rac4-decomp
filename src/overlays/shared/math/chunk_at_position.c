#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L01_0042AEC0 (src/levels/shared/L01_0042AE30.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 cur;
    u8 pad4[8];
    s32 count;
    u8 pad10[16];
    u8 entries[1][16];
} Struct_001F3FC0;
extern Struct_001F3FC0 chunk_state;
extern s32 func_L00_005BD188(s32, void *, void *);
/* Returns the index plus one of the last chunk plane that contains the position, or 0 when none
   does. */
s32 chunk_at_position(s32 position)
{
    s32 i;
    for (i = chunk_state.count - 1; i >= 0; i--) {
        if (func_L00_005BD188(position, chunk_state.entries[i], chunk_state.entries[i + 2])) {
            return i + 1;
        }
    }
    return 0;
}
