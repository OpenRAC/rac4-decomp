#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 prefix[0x1C];
    s32 value;
} Config;
extern s32 func_0054C070(s32, s32);
extern Config *func_0054BF00(s32);
extern u8 level_progress[];

/* Returns word +0x1C of a challenge's definition shifted right by the number of times it was
   completed, or 0 from the third time on. */
s32 func_0046BBF0(s32 world, s32 slot)
{
    s32 level = level_progress[slot * 12 + ((world - 1) % 20) * 0x304 + 9];
    s32 r;
    if (level < 3) {
        r = func_0054BF00(func_0054C070(world, slot))->value;
        r >>= level;
    } else {
        r = 0;
    }
    return r;
}
