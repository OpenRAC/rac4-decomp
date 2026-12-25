#include "common.h"
#include "names/pal/resident_data.h"

typedef struct Room {
    s32 x0;
    u8 pad4[0x7B9 - 0x4];
    u8 x7B9;
} Room;

extern Room match_results;

/* Invert the sign of the first word of the roster. */
void func_L00_0073F158(void)
{
    match_results.x0 = (s32)(0U - (u32)match_results.x0);
}
