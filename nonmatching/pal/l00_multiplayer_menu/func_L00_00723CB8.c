/* Not matching yet. BYTES 23/68 (11 words differ).
 * Differing instruction offsets include 0x14, 0x18, 0x1C, 0x20 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00723CB8 nonmatching/pal/l00_multiplayer_menu/func_L00_00723CB8.c --diff
 */
#include "common.h"

#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct {
    s32 index;
    u8 unknown04[0x2C];
    u8 status30;
} MenuProfile;

typedef struct {
    u8 unknown00[0x3C];
    MenuProfile *profile;
} MenuGlobals;

typedef struct {
    u8 unknown00[0x118];
    s32 mode;
} MenuContext;

s32 func_L00_00723CB8(void)
{
    const MenuProfile *profile = ((const MenuGlobals *)D_002234A4)->profile;
    s32 result = 0;

    if (profile->status30 == 0) {
        s32 mode;
        MenuContext *context = (MenuContext *)D_00220DD4;

        if (profile->index == -1) {
            mode = 7;
        } else {
            mode = 5;
        }
        result = 1;
        context->mode = mode;
    }
    return result;
}
