#include "common.h"

typedef struct {
    u8 pad00[0xA8];
    u8 remap[0x100];
} Options;

extern s32 D_0021EE54;
extern Options D_00171DB8;

s32 func_004913B8(s32 button, s32 player)
{
    if (D_0021EE54 != 1 && button == 1)
        return 3;
    if (D_00171DB8.remap[player]) {
        switch (button) {
        case 64:
            return 68;
        case 4:
        case 8:
            return 1;
        case 16:
            return 18;
        }
    }
    return button;
}
