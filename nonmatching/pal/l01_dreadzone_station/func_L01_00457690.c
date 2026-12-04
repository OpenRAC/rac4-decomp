/* PAL SCES_532.85 near miss.
 * SIZE 152/156. The mode guard and data loads are scheduled differently.
 * Retail copies the comparison result before the return delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00457690 nonmatching/pal/l01_dreadzone_station/func_L01_00457690.c --diff
 */
#include "pal/moby_class.h"

typedef struct Child {
    void *owner;
    u8 pad04[0x44];
    void *player;
} Child;

extern s32 D_0021DE98;
extern s32 D_L01_0021EC58;
extern u8 *D_00222E14;
extern u8 *D_00222E2C;

/* Look up the owner's class 0x2120 moby and test its active player and state. */
s32 func_L01_00457690(void *arg0)
{
    s32 mode;
    u8 *moby;
    u8 *end;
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
        if (((PalMobyClassView *)moby)->classId == 0x2120) {
            child = *(Child **)(moby + 0xAC);
            if (child->owner == arg0) {
                result = 0;
                if (child->player != NULL) {
                    result = moby[0x20] < 0xEu;
                }
                return result;
            }
        }
        moby += sizeof(PalMobyClassView);
    } while (moby < end);
    return 0;
}
