#include "common.h"

typedef struct {
    u8 prefix[0x1C];
    s32 value;
} Config;
extern s32 func_0054C070(s32, s32);
extern Config *func_0054BF00(s32);
extern u8 D_001F8878[];

s32 func_0046BBF0(s32 world, s32 slot)
{
    s32 level = D_001F8878[slot * 12 + ((world - 1) % 20) * 0x304 + 9];
    s32 r;
    if (level < 3) {
        r = func_0054BF00(func_0054C070(world, slot))->value;
        r >>= level;
    } else {
        r = 0;
    }
    return r;
}
