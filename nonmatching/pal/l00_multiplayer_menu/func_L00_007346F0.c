/* Not matching yet. BYTES 8/116 (2 words differ).
 * Differing instruction offsets include 0x10, 0x14.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_007346F0 nonmatching/pal/l00_multiplayer_menu/func_L00_007346F0.c --diff
 */
#include "common.h"

#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

extern void func_L00_00775AE8(void *record, s32 value);
extern void func_0015B380();
extern void func_0015A780();

/* Reset the menu record at D_002234A4+0x44, then refresh when both bytes are clear. */
void func_L00_007346F0(PalMultiplayerMenu *menu)
{
    void *context = D_002234A4;
    void *record = NULL;

    if (context != NULL)
        record = *(void **)((u8 *)context + 0x44);
    func_L00_00775AE8(record, 0);
    if (((u8 *)menu)[0x274] == 0 && ((u8 *)menu)[0x112C] == 0) {
        func_0015B380();
        func_0015A780();
    }
    func_L00_0071F2E0(menu);
    func_L00_0071FCE8((s32)menu);
}
