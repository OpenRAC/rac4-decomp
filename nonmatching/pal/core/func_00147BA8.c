/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 9/132 (6 words differ).
 * First differing words at +0x10, +0x18, +0x38, +0x40.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_00147BA8__pal nonmatching/pal/core/func_00147BA8.c --diff
 */
#include "common.h"
extern s32 D_0016F7D0, D_0016F890;
extern void *D_0016F8A0;
extern u8 D_70003210[];
extern u8 D_0019FAC0[], D_0019FFD0[];
extern s32 D_001A0080, D_001A0084;
extern void func_00147738(s32);
extern void func_00147B00(void *, void *, s32);
extern void func_001481C0(void *, void *, s32);
extern void func_00147B68(void);

s32 func_00147BA8__pal(void) {
    s32 length;
    if (D_0016F7D0 == 4) {
        func_00147738(D_0016F890);
        func_00147B00(D_0019FAC0, D_70003210, D_001A0080);
        length = D_001A0084;
        func_001481C0(D_0016F8A0, D_0019FFD0, length);
        func_00147B68();
        D_0016F890 = 1;
    }
    return 0;
}
