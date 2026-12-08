/* PAL SCES_532.85 near miss. SIZE ours 176 / disc 184.
 * Retail retains four saved registers and keeps the table base and scaled offset live separately. This candidate still saves only three.
 * Reproduce: python tools/check_func.py --version pal func_004B9818 nonmatching/pal/game/func_004B9818.c --diff
 */
#include "pal/menu_selection_0030A260.h"

extern s32 func_00505B20(void);
extern s32 func_004A1A60(s32 *group, s32 index);
extern s32 func_00505328(s32 handle, u32 color);

/* Paint the selected row's two labels, in the brighter color when its flag byte is set. */
void func_004B9818(void) {
    u32 stateBase = (u32)D_L00_00310060;
    PalResidentOptionState *state;
    u32 table;
    u32 off;
    u32 color = 0x80404040;

    stateBase -= 0u - ((u32)func_00505B20() << 4);
    state = (PalResidentOptionState *)stateBase;
    table = (u32)D_L00_004CA688;
    off = (u32)state->selected * sizeof(PalResidentOption);
    if (*(u8 *)(off - (0u - table)) != 0) {
        color = 0x80808080;
    }
    func_00505328(func_004A1A60(&D_L00_00221890, *(s32 *)(table + off + 8)), color);
    table -= 0u - off;
    func_00505328(func_004A1A60(&D_L00_00221890, *(s32 *)(table + 0xC)), color);
}
