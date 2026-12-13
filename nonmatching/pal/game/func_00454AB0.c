/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 16/156 (8 words differ).
 * First differing words at +0x4, +0x8, +0x10, +0x14.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_00454AB0 nonmatching/pal/game/func_00454AB0.c --diff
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

extern u8 D_00174480[], D_0017CFC0[], D_003E5980[];
extern Type2 D_00173C80[], D_0017C780[], D_003F0680[];
extern s32 D_0021DE98;
extern u8 D_0021EE98;
extern u8 *D_0021DF20[3];
extern Type1 *D_0021DF30[3];
extern u8 *D_0021DF40[3];
extern void func_004547C0(s32, u8 *, Type2 *);
extern void func_00454B68(s32);

void func_00454AB0(void) {
    func_004547C0(0, D_00174480, D_00173C80);
    func_004547C0(1, D_0017CFC0, D_0017C780);
    if (D_0021DE98 < 0 || D_0021EE98 != 0) {
        func_004547C0(2, D_003E5980, D_003F0680);
    } else {
        D_0021DF20[2] = 0;
        D_0021DF30[2] = NULL;
        D_0021DF40[2] = NULL;
    }
    func_00454B68(0);
}
