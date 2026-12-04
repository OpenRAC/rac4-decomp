/* Not matching yet. BYTES 5/376 (2 words differ).
 * Differing instruction offsets include 0xB0, 0xB8.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_0040FD38 nonmatching/pal/l41_battledome_tower/func_L41_0040FD38.c --diff
 */
#include "common.h"
#include "pal/mask_state.h"

typedef struct {
    u8 pad0[0xD];
    u8 fD;
    u8 padE[3];
    u8 f11;
    u8 pad12[0xE];
    s8 f20;
    u8 pad21[2];
    s8 f23;
} ModeState;

extern s32 D_0021DE98;
extern s32 func_00472E40(s32);

s32 func_L41_0040FD38(s32 arg0)
{
    s32 mode = 0;
    s32 result;
    s32 id;

    switch (arg0) {
    case 1:
        mode = 2;
        break;
    case 2:
        mode = 3;
        if (((ModeState *)D_0021E078)->fD == 0 || ((ModeState *)D_0021E078)->f23 != 0 || (id = D_0021DE98, id == 0x29) ||
            id == 0x3D || id == 0x30 || id == 0x44)
            mode = 2;
        if (((ModeState *)D_0021E078)->f11 == 0)
            mode--;
        break;
    case 3:
        mode = arg0;
        if (((ModeState *)D_0021E078)->f20 != 0)
            mode = 2;
        break;
    }
    result = func_00472E40(mode) + 1;
    if (arg0 == 2) {
        if (((ModeState *)D_0021E078)->fD == 0 || ((ModeState *)D_0021E078)->f23 != 0 || (id = D_0021DE98, id == 0x29) ||
            id == 0x3D || id == 0x30 || id == 0x44)
            result++;
        if (((ModeState *)D_0021E078)->f11 == 0) {
            if (result == 2)
                result++;
        }
    }
    if (arg0 == 3 && ((ModeState *)D_0021E078)->f20 != 0) {
        if (result == 2)
            result++;
    }
    return result;
}
