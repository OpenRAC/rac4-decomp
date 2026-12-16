#include "common.h"

typedef struct {
    u8 prefix[0x20];
    s32 value;
} Config;
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);
extern s32 func_0045CB50(void);
extern s32 D_0021DE10;
extern f32 D_003DB060[];
extern u8 D_001F87F0[];

/* Scale the slot value by world or reduce it according to the saved level. */
s32 func_0046B3B8(s32 world, s32 slot)
{
    Config *config = func_0054A998(func_0054AB08(world, slot));
    s32 value = config->value;

    if (func_0045CB50()) {
        value = (s32)((f32)value * D_003DB060[(D_0021DE10 - 1) % 20]);
        value /= 1000;
        value *= 1000;
    } else {
        s32 level = D_001F87F0[slot * 12 + ((world - 1) % 20) * 0x304 + 9];
        if (level >= 3)
            value = 0;
        else if (level)
            value >>= level;
    }
    return value;
}
