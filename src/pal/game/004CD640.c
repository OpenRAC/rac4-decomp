#include "common.h"

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_0021DE98;
extern s32 D_0021F218;
extern u32 D_00171C94[];
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 player);
extern s32 func_004CCFD8(s32 category);
extern s32 func_004CDC60(s32 category);
extern s32 func_0047D4E8(void);
extern u8 func_0047D278(s32 level);
extern s32 func_00548DA0(u8 *progress, s32 level);

s32 func_004CD640(s32 category)
{
    u8 *player;
    u8 *scenario;
    s32 level;

    if ((u32)category - 8 < 2) {
        return 1;
    }
    if (category < 8) {
        if (D_0021EE54 == 0 && D_0021EE58 == 1) {
            player = func_00510BE8(func_00505B20());
            level = func_004CCFD8(category);
            return func_00548DA0(*(void **)(player + 0x26E4), level);
        }
        scenario = (u8 *)func_0047D4E8();
        if (scenario != 0 && *(s32 *)(scenario + 0x1D0) == 0) {
            return 0;
        }
        if (D_0021DE98 == 1 && D_0021F218 == 0 &&
            (D_00171C94[0] & 0x10000000) == 0) {
            return 0;
        }
        return func_0047D278(func_004CDC60(category));
    } else {
        player = func_00510BE8(func_00505B20());
        level = func_004CDC60(category);
        return func_00548DA0(*(void **)(player + 0x26E4), level);
    }
}
