/* Not matched: PAL SCES_532.85.
 * BYTES 10/588 (10 words differ).
 * Same size and code; in both state-set calls on p->xBC retail keeps the p->x268 slti result
 * in $v1 and the method pointer in $v0, this version swaps them (allocator tie).
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00728D00 nonmatching/pal/l00_multiplayer_menu/func_L00_00728D00.c --diff
 */
#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
} VTable;
struct VObj {
    u8 pad0[0x4];
    s32 x4;
    u8 pad8[0x58 - 0x8];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xBC];
    VObj *xBC;
    u8 padC0[0xD8 - 0xC0];
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    u8 padF0[0x230 - 0xF0];
    s32 x230;
    u8 pad234[0x268 - 0x234];
    s32 x268;
} Obj;

extern s32 func_L00_0071F750(Obj *, s32, s32);
extern s32 func_L00_007697C0(s32);

s32 func_L00_00728D00(Obj *p, s32 button) {
    if (button == 3 || button == 4) {
        switch (p->x230) {
        case 3:
        case 10:
        case 11:
        case 12:
        case 13:
            p->xBC->x58->x20(p->xBC, p->x268 > 0 ? 2 : 3, 0);
            p->xD8->x58->x20(p->xD8, 2, 0);
            if (p->xDC->x4 != 3) {
                p->xDC->x58->x20(p->xDC, 2, 0);
            }
            p->xE0->x58->x20(p->xE0, 2, 0);
            p->xE4->x58->x20(p->xE4, 2, 0);
            p->xE8->x58->x20(p->xE8, 4, 0);
            p->xEC->x58->x20(p->xEC, 4, 0);
            if (p->x230 == 13) {
                func_L00_0071F750(p, 15, 0);
            } else {
                func_L00_0071F750(p, 14, 0);
            }
            func_L00_007697C0(0xA1);
            return 1;
        case 14:
        case 15:
            p->xBC->x58->x20(p->xBC, p->x268 > 0 ? 4 : 3, 0);
            p->xD8->x58->x20(p->xD8, 4, 0);
            if (p->xDC->x4 != 3) {
                p->xDC->x58->x20(p->xDC, 4, 0);
            }
            p->xE0->x58->x20(p->xE0, 4, 0);
            p->xE4->x58->x20(p->xE4, 4, 0);
            p->xE8->x58->x20(p->xE8, 2, 0);
            p->xEC->x58->x20(p->xEC, 2, 0);
            if (p->x230 == 14) {
                func_L00_0071F750(p, 12, 0);
            } else {
                func_L00_0071F750(p, 13, 0);
            }
            func_L00_007697C0(0xA1);
            return 1;
        }
    }
    return 0;
}
