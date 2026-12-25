#include "vu0.h"

extern s32 D_0021DE3C;
extern s32 func_004980B0(s32, s32);

/* Returns 1 when D_0021DE3C is 0 and the player may use the menu, else 0. */
s64 func_0049B0E0(s32 player) {
    s64 value0;
    s32 value1;
    s32 value2;
    s32 value3;

    value1 = D_0021DE3C;
    value0 = 0;
    if (value1 == 0) {
        value2 = func_004980B0(player, 0);
        value3 = ((u32)(0) < (u32)(value2));
        value0 = value3;
    }
    return value0;
}
