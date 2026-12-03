/* PAL SCES_532.85 near miss. SIZE 180/176.
 * These stores target the PAL page and the existing shared menu global.
 * Retail uses a single GP-relative store for the menu global. The compiler
 * emits a high/low address pair when the definition is in another file.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0075A808
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0075A808.c --diff.
 */
#include "pal/menu_handoff.h"

extern void func_0045CD78(void);
extern void func_L00_005C6768(s32 first, s32 second);
extern const char *func_0045E850(s32 stringId);
extern void func_L00_005C6810(const char *first, const char *second, const char *third, s8 flag);
extern s32 D_0022168C;

void func_L00_0075A808(PalMenuHandoffChild *menu)
{
    const char *first;
    const char *second;
    const char *third;

    func_0045CD78();
    func_L00_005C6768(0x20, 0x10);
    first = func_0045E850(0x8E3);
    second = func_0045E850(0x8DF);
    third = func_0045E850(0x11E9);
    func_L00_005C6810(first, second, third, 0);
    func_0047FEB0(4, 1, 8, 0, 0);
    D_L00_0021DF08 = 6;
    menu->methods->refresh(menu);
    D_0022168C = 5;
}
