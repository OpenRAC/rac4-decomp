/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 62/508 (26 words differ).
 * First differing words at +0x30, +0x34, +0x38, +0x3C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006832F0 nonmatching/pal/shared/func_L00_006832F0.c --diff
 */
#include "common.h"
typedef struct Type1 {
    u8 pad0[0x20];
    s8 f20;
    u8 pad21[0x7];
    struct Type1 *f28;
    u8 pad2C[0x8];
    u16 f34;
    u8 pad36[0x72];
    void (*fA8)(struct Type1 *);
    u8 padAC[0x10];
    s16 fBC;
} Type1;

extern void func_00163598(f32);
extern s32 func_L00_005D96A0(void);
extern s32 func_L00_006796F8(void);
extern void *func_00511CC0(s32);
extern void func_00459BF0(s32, s32, s32);
extern void func_0046F008(Type1 *);
extern Type1 *func_L00_005E62E0(void *);
extern void func_00470FD0(Type1 *);
extern s32 func_0047FEB0(s32, s32, s32, s32, s32);
extern s32 func_0048ACE8(void *, s32, s32 *);
extern void func_0048AD48(void *, s32);
extern void func_004916B0(void);
extern void func_004E17B8(s32 *);
extern void func_004E64B8(void);
extern void func_L00_00679650(void);
extern void func_004EC2D8(s32);
extern void func_004FF510(void);
extern void func_004FF548(void);

extern s32 D_0021EC94;
extern s32 D_0021DE3C;
extern Type1 *D_00222574;
extern u8 D_00222578[];
extern u8 D_00222648[];
typedef struct {
    s32 x, y;
} Size;
extern Size D_00172048;

void func_L00_006832F0(s32 arg0) {
    s32 sp0;
    Type1 *p;

    if (arg0 == 0) {
        func_00511CC0(0);
    }
    func_00459BF0(0, 0, 0);
    D_00172048.x = 0x400;
    D_00172048.y = 0x400;
    func_004E17B8(&D_00172048.x);
    func_00163598(0.0f);
    if (func_0048ACE8(D_00222648, D_0021EC94, &sp0) != 0 && sp0 == 4) {
        func_0048AD48(D_00222648, D_0021EC94);
    }
    if (func_L00_005D96A0() == 3 && D_0021DE3C == 0 && func_0047FEB0(4, 1, 1, 0, 0) == 0) {
        return;
    }
    if (func_L00_006796F8() != 0) {
        return;
    }
    func_004E64B8();
    func_004FF510();
    D_00222574 = func_L00_005E62E0(D_00222578);
    func_004FF548();
    p = D_00222574;
    while (p != 0) {
        if (p->f20 >= 0) {
            s16 id = p->fBC;
            if (id == 0xDC1) {
                p->fA8(p);
                if (!(p->f34 & 4)) {
                    func_00470FD0(p);
                }
            } else if (id == 0xCB2 || id == 0xB02 || id == 0x259 || id == 0xA5C || id == 0x1192) {
                func_0046F008(p);
                func_00470FD0(p);
            }
        }
        p = p->f28;
    }
    func_004EC2D8(0);
    func_004916B0();
    func_L00_00679650();
}
