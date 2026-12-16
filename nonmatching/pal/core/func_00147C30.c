/* cflags: -G0 -fno-opt-stack */
/* PAL SCES_532.85 near miss. BYTES 3/164 (3 words differ).
 * First differing words at +0x40, +0x4C, +0x50.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_00147C30__pal nonmatching/pal/core/func_00147C30.c --diff
 */
#include "common.h"
extern int D_0016F7D0, D_0016F890, D_0016F8A0, D_001A0080, D_001A0084;
extern u8 D_70003210[], D_0019FAC0[], D_0019FFD0[];
extern void func_00147810(int);
extern void func_00147B00(void *, void *, int);
extern void func_001481C0(int, void *, int);
extern void func_00147B68(void);
typedef struct {
    int pad;
    void *src;
    int dst;
} Transfer;
int func_00147C30__pal(Transfer **p) {
    Transfer *t;
    if (D_0016F7D0 == 4) {
        func_00147810(D_0016F890);
        func_00147B00(D_0019FAC0, D_70003210, D_001A0080);
        func_001481C0(D_0016F8A0, D_0019FFD0, D_001A0084);
        func_00147B68();
        D_0016F890 = 1;
    }
    t = p[7];
    func_001481C0(t->dst, t->src, 0x3210);
    return 0;
}
