/* Not matching yet. BYTES 21/136 (8 words differ).
 * The dialog argument setup and the state store use different registers. The draft retains the established sound and dialog prototypes.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00757C28 nonmatching/pal/l00_multiplayer_menu/func_L00_00757C28.c --diff
 */
#include "common.h"
#include "pal/dialog_71d890.h"

extern struct Context *D_00220DD4;
extern s32 D_L00_00221484;
extern s32 D_L00_00221494;
extern s32 D_00171DC4[];

extern s32 func_L00_007697C0(s32 identifier);
extern const char *func_0045E850(s32 id);

/* Ask for confirmation and update the selected value. */
s32 func_L00_00757C28(void)
{
    func_L00_007697C0(0x6C);
    if (func_L00_0071D890(0.6f, D_00220DD4, 0, (s32)func_0045E850(0x1CAA), 3, 0, 1, 0) == 1) {
        D_00171DC4[0] = D_L00_00221484;
        func_L00_007697C0(0x6D);
        D_L00_00221494 = 7;
    } else {
        func_L00_007697C0(0x6E);
    }
    return 1;
}
