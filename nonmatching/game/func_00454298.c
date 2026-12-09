/* SIZE ours 148 / disc 156.
 * The three calls now interleave their address pairs. The first fallback
 * branch takes a GP-relative store in its delay slot and retail uses three
 * absolute stores.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00454298 nonmatching/game/func_00454298.c --diff
 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
} Type1;

typedef struct {
    s32 n;
    Type1 e[1];
} Type2;

extern u8 D_001743C0[], D_0017CF80[], D_003E5940[];
extern Type2 D_00173C00[], D_0017C740[], D_003F0640[];
extern s32 D_0021DE10;
extern u8 D_0021EE18;
extern s32 D_0021DEA0;
extern Type1 *D_0021DEB0;
extern u8 *D_0021DEC0;
extern void func_00453FA8(s32, s32, Type2 *);
extern void func_00454350(s32);

void func_00454298(void)
{
    func_00453FA8(0, (s32)D_001743C0, D_00173C00);
    func_00453FA8(1, (s32)D_0017CF80, D_0017C740);
    if (D_0021DE10 < 0 || D_0021EE18 != 0) {
        func_00453FA8(2, (s32)D_003E5940, D_003F0640);
    } else {
        D_0021DEA0 = 0;
        D_0021DEB0 = NULL;
        D_0021DEC0 = NULL;
    }
    func_00454350(0);
}
