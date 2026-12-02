/* PAL SCES_532.85 near miss.
 * SIZE 152/156. The shared return differs by one instruction, with a nop delay and an extra sltiu result copy in retail.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00457690 nonmatching/pal/l01_dreadzone_station/func_L01_00457690.c --diff
 */
#include "common.h"

typedef struct Child {
    void *owner;
    u8 pad04[0x44];
    s32 f48;
} Child;

typedef struct Moby {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Child *child;
    u8 padB0[0xC];
    s16 classId;
    u8 padBE[0x42];
} Moby;

extern s32 D_0021DE98;
extern s32 D_L01_0021EC58;
extern Moby *D_00222E14;
extern Moby *D_00222E2C;

/* Find the moby of class 0x2120 owned by arg0 and report whether its state is below 0xE. */
s32 func_L01_00457690(void *arg0)
{
    s32 mode;
    Moby *moby;
    Moby *end;
    Child *child;
    s32 result;

    mode = D_0021DE98;
    if (mode != 1 && mode != 0x15) {
        return 0;
    }
    if (D_L01_0021EC58 != 8) {
        return 0;
    }
    moby = D_00222E14;
    end = D_00222E2C;
    if (moby >= end) {
        return 0;
    }
    do {
        if (moby->classId == 0x2120) {
            child = moby->child;
            if (child->owner == arg0) {
                result = 0;
                if (child->f48 != 0) {
                    result = moby->f20 < 0xEu;
                }
                return result;
            }
        }
        moby += 1;
    } while (moby < end);
    return 0;
}
