/* SIZE ours 232 / disc 260. The mode test and entry selection generate fewer instructions. Not part of the build.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_004BF7D8 nonmatching/game/func_004BF7D8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 f4, f8;
} Type1;

typedef struct {
    u8 pad0[8];
    Type1 *f8;
    u8 padC[0xC];
} Type2;

typedef struct {
    u8 pad0[0x220];
    Type2 *f220;
    u8 pad224[0x18];
    s32 f23C, f240;
    u8 pad244[0x14];
} Type3;

typedef struct {
    u8 pad0[0x300];
    u8 flags;
    u8 pad301[3];
} Type4;

extern Type3 D_0030B358[];
extern Type4 D_001F87F0[];
extern s32 D_0021DE10, D_0021EDD4, D_0021EDD8;
extern s32 func_00505B20(void);

/* Find the last unused menu entry for the current level. */
s32 func_004BF7D8(void)
{
    s32 player = func_00505B20();
    s32 level = D_0021DE10;
    Type3 *menu = &D_0030B358[player];
    s32 found = -1;

    if (!(D_001F87F0[(level - 1) % 20].flags & 8) && menu->f23C > 0) {
        s32 index = 0;
        s32 count = menu->f23C;
        s32 mode = D_0021EDD4;
        s32 alternate = D_0021EDD8 ^ 1;

        do {
            s32 entry = index < 0 ? menu->f240 : index;
            Type1 *item = (entry < 0 ? (Type2 *)0 : &menu->f220[entry])->f8;
            s32 id = item->f4;

            if (!mode && !alternate)
                id += 20;
            if (id == level && item->f8 == 0)
                found = index;
        } while (++index < count);
    }
    return found;
}
