/* cflags: -mno-split-addresses -G0 */
/* PAL SCES_532.85. SIZE 140/144. The compiler coalesces the context base and puts the profile load in a branch-likely slot. This revision uses the existing pointer declarations in place of the earlier draft's literal addresses.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00727320 nonmatching/pal/l00_multiplayer_menu/func_L00_00727320.c --diff
 */
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct {
    s32 f00;
    u8 pad04[0x2c];
    u8 f30;
} Type1;

typedef struct {
    u8 pad00[0xa8];
    u8 fA8;
} Type2;

/* Select a menu state when the profile permits opening the menu. */
s32 func_L00_00727320(void)
{
    Type1 *profile;
    u8 *context;
    Type2 *item;
    Type2 *active;

    profile = *(Type1 **)((u8 *)D_002234A4 + 0x3c);
    context = (u8 *)D_00220DD4;
    if (profile->f30) {
        item = *(Type2 **)(context + 0x108);
        active = NULL;
        if (item != NULL)
            active = item->fA8 == 1 ? item : NULL;
        if (active == NULL)
            *(s32 *)(context + 0x11c) = 8;
        return 1;
    }
    if (profile->f00 >= 0) {
        item = *(Type2 **)(context + 0x108);
        active = NULL;
        if (item != NULL)
            active = item->fA8 == 1 ? item : NULL;
        if (active == NULL)
            *(s32 *)(context + 0x11c) = 5;
        return 1;
    }
    return 0;
}
