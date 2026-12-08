/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_L00_006A57B8 called with an argument.
 * It passes an argument to func_L00_006A57B8, which src/overlays/shared/L00_006A57B8.c defines
 * (void), so it stays out of src/ until that definition is reconciled. func_L00_005C8380 is also
 * called with an argument against a (void) definition, as src/pal/overlays/l41_battledome_tower/L41_0040E7C0.c
 * already does.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0040EDE0 nonmatching/pal/l41_battledome_tower/func_L41_0040EDE0.c --diff
 */
#include "common.h"

s32 D_002212B0[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};

extern s32 *D_0021DE2C;
extern s32 D_L41_00381538[];
extern s32 D_00381550[];
extern f32 D_L41_00381580[];
extern f32 D_L41_003815B0[];

extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32);
/* The level 41 instances take an argument (func_L00_006A57B8 forwards it to func_00505148). */
extern s32 func_L00_005C8380(s32);
extern void func_L00_006A57B8(s32);
extern u32 func_L00_004F72B0(void);
extern s32 func_00502940(s32, s32, s32, s32, s32, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_00506E68(s32, u32);
extern s32 func_00505040(u32, s32);
extern s32 func_004A1720(u32);
extern s32 func_L00_0069F6B8(s32, f32, f32);
extern s32 func_L00_006A0070(s32, f32, f32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_L00_0069CD40(s32, s32, s32);
extern s32 func_00505B70(s32, s32);
extern void func_L41_0040E218(s32, s32);

/* Builds the player's slot widgets in group 0xA0000 and the 0xA0001 label, then refreshes the four entries. */
void func_L41_0040EDE0(s32 arg0)
{
    s32 saved;
    s32 index;
    s32 i;
    s32 j;

    saved = func_00505B20();
    func_00505AD8(arg0);
    index = func_L00_005C8380(arg0);
    if (*D_0021DE2C >= 2 || index < 0) {
        index = 3;
    }
    func_L00_006A57B8(0xA0000);
    func_00502940(func_L00_004F72B0(), 0, D_L41_00381538[index], 1, 0, D_00381550[index]);
    func_00506000(D_00381550[index], 0);
    func_00506E68(0xA0000, D_00381550[index]);
    for (i = 0; i < 4; i++) {
        func_00506000(D_00381550[index] + D_002212B0[i], 0);
        func_00505040(D_00381550[index] + D_002212B0[i], 1);
    }
    func_004A1720(0xA0001);
    func_L00_0069F6B8(0xA0001, 0.15f, D_L41_00381580[index] + 0.055f);
    func_L00_006A0070(0xA0001, D_L41_003815B0[index], D_L41_003815B0[index]);
    func_L00_0069D408(0xA0001, 0xD0D0D0);
    func_00505040(0xA0001, 1);
    func_L00_0069CD40(0xA0001, 3, 2);
    func_00506000(0xA0001, 0);
    func_00506E68(0xA0000, 0xA0001);
    for (j = 0; j < 4; j++) {
        func_L41_0040E218(arg0, j);
    }
    func_00505B70(6, 0xA0000);
    func_00505AD8(saved);
}
