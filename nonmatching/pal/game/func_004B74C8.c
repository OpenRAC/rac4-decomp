/* PAL SCES_532.85 near miss. BYTES 6/356 (2 words differ).
 * First differing words at +0x64, +0x68.
 * Review field widths and signedness.
 * Reproduce with python3 tools/check_func.py --version pal func_004B74C8 nonmatching/pal/game/func_004B74C8.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad[0x1E4];
} Type1;

extern Type1 D_003099F0[];
extern s32 D_0021DE98;

extern const char *func_0045E850(s32);
extern void func_004A0F28(s32 arg0, s32 arg1);
extern void func_004B6CE8(s32 arg0);
extern void func_004B6D08(s32 arg0, const char *arg1, void (*arg2)(), s64 arg3);
extern void func_004B6D60(s32 arg0, void (*arg1)(), const char *arg2);
extern void func_004B7AF0();
extern void func_004B8180();
extern void func_004B8288();
extern void func_004B82E0();
extern void func_004B8338();
extern void func_004B8390();
extern void func_004B83E8();

void func_004B74C8(s32 arg0) {
    const char *t;

    func_004A0F28(arg0, D_003099F0[arg0].f8);
    func_004B6CE8(arg0);
    t = func_0045E850(0x2383);
    func_004B6D08(arg0, t, func_004B82E0, D_0021DE98 != 15 && D_0021DE98 != 35);
    func_004B6D08(arg0, func_0045E850(0x3469), func_004B8180, 1);
    func_004B6D08(arg0, func_0045E850(0x31CE), func_004B8390, 1);
    func_004B6D08(arg0, func_0045E850(0x1C1), func_004B8288, 1);
    func_004B6D08(arg0, func_0045E850(0x139E), func_004B8338, 1);
    func_004B6D08(arg0, func_0045E850(0x31CF), func_004B83E8, 1);
    func_004B6D08(arg0, func_0045E850(0x362D), func_004B7AF0, 1);
    func_004B6D60(arg0, func_004B7AF0, func_0045E850(0x237C));
}
