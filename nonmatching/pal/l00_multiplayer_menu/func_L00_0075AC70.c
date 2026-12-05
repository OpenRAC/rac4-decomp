/* SCES_532.85 near miss.
 * BYTES 4/60 (1 word differs). The final sign test uses SRL where retail uses signed SLTI after NOR.
 * All five relocations resolve in the L00 PAL placement. The GP load in the
 * final call delay slot reaches D_0021DDF8 at GP-0x7C07.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_0075AC70 nonmatching/pal/l00_multiplayer_menu/func_L00_0075AC70.c --diff
 */
#include "common.h"

extern void func_0015A080(void);
extern s32 func_00138D70(s32 mode);
extern void func_00466B58(void);
extern s32 func_L00_005DCE80(s32 *);
extern s32 *D_0021DDF8;

s32 func_L00_0075AC70(void)
{
    func_0015A080();
    func_00138D70(0);
    func_00466B58();
    return func_L00_005DCE80(D_0021DDF8) >= 0;
}
