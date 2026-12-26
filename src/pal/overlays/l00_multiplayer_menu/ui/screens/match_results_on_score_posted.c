#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Room {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} Room;

extern Room match_results;

/* Invert the sign of the first word of the roster. */
void match_results_on_score_posted(void)
{
    match_results.x0 = (s32)(0U - (u32)match_results.x0);
}
