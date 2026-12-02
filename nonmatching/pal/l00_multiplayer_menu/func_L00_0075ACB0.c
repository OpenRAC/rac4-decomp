/* PAL SCES_532.85 near miss.
 * BYTES 6/360 (6 words differ). Two storage-pointer sequences exchange v0 and v1.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0075ACB0 nonmatching/pal/l00_multiplayer_menu/func_L00_0075ACB0.c --diff
 */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/multiplayer_menu.h"

extern s32 *D_0021DDF8;
extern s32 *D_0021DDFC;
extern void *D_0021DE00;
extern u8 D_001719C8[];

extern s32 func_L00_005DD0C8(s32 *first, s32 *second, void *source, u32 limit, u32 *out);
extern s32 func_L00_005DCDC0(s32 *first, u32 size);
extern s32 func_L00_0075AC70(void);
extern const char *func_0045E850(s32 id);
extern s32 func_00469D70(s32 *first, s32 limit, void *out);
extern void func_00157888(s32 value);

// Validate and handle the current storage operation, then update the menu.
s32 func_L00_0075ACB0(PalMultiplayerMenu *menu)
{
    u32 value;
    void *dialog;
    register f32 scale;

    if (func_L00_005DD0C8(D_0021DDF8, D_0021DDFC, D_0021DE00, 0x10000, &value) == 0) {
        if (func_L00_005DCDC0(D_0021DDF8, value) != 0) {
            const char *label;
            u8 *state;

            dialog = D_00220DD4;
            label = func_0045E850(0x3776);
            scale = 0.6f;
            func_L00_0071D890(dialog, 0, (s32)label, 4, func_L00_0075AC70, 0, scale, 0);
            state = D_001719C8;
            if (*(s32 *)(state + 0x1D4) != 0) {
                dialog = D_00220DD4;
                label = func_0045E850(0x3789);
                func_L00_0071D890(dialog, 0, (s32)label, 4, NULL, 0, scale, 0);
                *(s32 *)(state + 0x1D4) = 0;
            }
        }
        if (func_00469D70(D_0021DDF8, 0x10000, &value) == 0) {
            func_00157888(0x50);
            return 1;
        }
    }

    D_0021DDF8[0] = 0;
    D_0021DDF8[3] = 0;
    dialog = D_00220DD4;
    func_L00_0071D890(dialog, 0, (s32)func_0045E850(0x3789), 4, NULL, 0, 0.6f, 0);
    return 0;
}
