#include "common.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0xA4];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xD4 - 0xAC];
    void (*xD4)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xBC];
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    VObj *xF0;
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    VObj *x108;
    VObj *x10C;
    VObj *x110;
    VObj *x114;
    VObj *x118;
    VObj *x11C;
    VObj *x120;
    VObj *x124;
    VObj *x128;
    VObj *x12C;
    VObj *x130;
    VObj *x134;
    u8 pad138[0x735 - 0x138];
    u8 x735;
    u8 x736;
    u8 x737;
    u8 x738;
    u8 x739;
    u8 x73A;
    u8 x73B;
    u8 x73C;
    u8 pad73D[0x73F - 0x73D];
    u8 x73F;
    u8 x740;
    u8 x741;
    u8 x742;
    u8 x743;
    u8 x744;
    u8 x745;
    u8 x746;
    u8 x747;
    u8 x748[4];
    u8 x74C;
} Obj;

extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(s32 *, s32);
extern s32 func_L00_007694B8(s32);
extern s32 func_L00_00764E48(s32);

/* Read values from ws through func_L00_0070C538 into the widgets of p by mode, then into its flag bytes. */
void func_L00_007334F0(Obj *p, s32 *ws) {
    s32 v;
    s32 i;
    s32 *list;

    v = func_L00_0070C538(ws, func_L00_0070C410(0x5));
    if (v == 0) {
        p->xBC->x58->xA4(p->xBC, 0);
        p->xE4->x58->xD4(p->xE4, func_L00_0070C538(ws, func_L00_0070C410(0x40)) * 5 + 5);
        p->xE8->x58->xD4(p->xE8, func_L00_0070C538(ws, func_L00_0070C410(0x8)));
        p->xEC->x58->xD4(p->xEC, func_L00_0070C538(ws, func_L00_0070C410(0x9)));
        p->xF0->x58->xD4(p->xF0, func_L00_0070C538(ws, func_L00_0070C410(0xA)));
        p->xF4->x58->xA4(p->xF4, func_L00_0070C538(ws, func_L00_0070C410(0x3D)) == 0);
        if (func_L00_0070C538(ws, func_L00_0070C410(0x31)) != 0) {
            p->xF8->x58->xA4(p->xF8, func_L00_0070C538(ws, func_L00_0070C410(0x37)) != 0 ? 1 : 2);
        } else {
            p->xF8->x58->xA4(p->xF8, 0);
        }
    } else if (v == 3) {
        p->xBC->x58->xA4(p->xBC, 1);
        p->x118->x58->xD4(p->x118, func_L00_0070C538(ws, func_L00_0070C410(0x8)));
        p->x11C->x58->xD4(p->x11C, func_L00_0070C538(ws, func_L00_0070C410(0x9)));
        p->x120->x58->xA4(p->x120, func_L00_0070C538(ws, func_L00_0070C410(0x36)) != 0);
        p->x124->x58->xA4(p->x124, func_L00_0070C538(ws, func_L00_0070C410(0x39)) != 0);
        p->x128->x58->xD4(p->x128, func_L00_0070C538(ws, func_L00_0070C410(0xA)));
    } else if (v == 4) {
        p->xBC->x58->xA4(p->xBC, 2);
        p->x12C->x58->xD4(p->x12C, func_L00_0070C538(ws, func_L00_0070C410(0x8)));
        p->x134->x58->xA4(p->x134, func_L00_0070C538(ws, func_L00_0070C410(0x9)) / 2);
        p->x130->x58->xA4(p->x130, func_L00_0070C538(ws, func_L00_0070C410(0x3F)));
    } else if (v == 1) {
        p->xBC->x58->xA4(p->xBC, 3);
        p->x108->x58->xD4(p->x108, func_L00_0070C538(ws, func_L00_0070C410(0x8)));
        p->x10C->x58->xA4(p->x10C, func_L00_0070C538(ws, func_L00_0070C410(0x9)) != 0);
        p->x110->x58->xA4(p->x110, func_L00_0070C538(ws, func_L00_0070C410(0xA)) != 0);
        p->x114->x58->xA4(p->x114, func_L00_0070C538(ws, func_L00_0070C410(0x3E)) != 0);
    } else if (v == 2) {
        p->xBC->x58->xA4(p->xBC, 4);
        p->xFC->x58->xD4(p->xFC, func_L00_0070C538(ws, func_L00_0070C410(0x8)));
        p->x104->x58->xA4(p->x104, func_L00_0070C538(ws, func_L00_0070C410(0xA)) != 0);
    }
    v = func_L00_0070C538(ws, func_L00_0070C410(0x3));
    p->xC0->x58->xA4(p->xC0, func_L00_007694B8(v));
    p->xC8->x58->xD4(p->xC8, func_L00_0070C538(ws, func_L00_0070C410(0x43)) * 5);
    p->xCC->x58->xA4(p->xCC, func_L00_0070C538(ws, func_L00_0070C410(0x42)));
    p->xD4->x58->xA4(p->xD4, func_L00_0070C538(ws, func_L00_0070C410(0x3B)) != 0);
    if (func_L00_0070C538(ws, func_L00_0070C410(0x3C)) != 0) {
        p->xD4->x58->xA4(p->xD4, 2);
    }
    p->xD8->x58->xA4(p->xD8, func_L00_0070C538(ws, func_L00_0070C410(0x33)) != 0);
    p->xDC->x58->xA4(p->xDC, func_L00_0070C538(ws, func_L00_0070C410(0x35)) != 0);
    p->xE0->x58->xA4(p->xE0, func_L00_0070C538(ws, func_L00_0070C410(0x34)) != 0);
    p->x735 = func_L00_0070C538(ws, func_L00_0070C410(0x11)) != 0;
    p->x736 = func_L00_0070C538(ws, func_L00_0070C410(0x12)) != 0;
    p->x737 = func_L00_0070C538(ws, func_L00_0070C410(0x13)) != 0;
    p->x738 = func_L00_0070C538(ws, func_L00_0070C410(0x14)) != 0;
    p->x739 = func_L00_0070C538(ws, func_L00_0070C410(0x15)) != 0;
    p->x73A = func_L00_0070C538(ws, func_L00_0070C410(0x16)) != 0;
    p->x73B = func_L00_0070C538(ws, func_L00_0070C410(0x17)) != 0;
    p->x73C = func_L00_0070C538(ws, func_L00_0070C410(0x18)) != 0;
    p->x73F = func_L00_0070C538(ws, func_L00_0070C410(0x19)) != 0;
    p->x740 = func_L00_0070C538(ws, func_L00_0070C410(0x1A)) != 0;
    p->x741 = func_L00_0070C538(ws, func_L00_0070C410(0x1B)) != 0;
    p->x742 = func_L00_0070C538(ws, func_L00_0070C410(0x1C)) != 0;
    p->x743 = func_L00_0070C538(ws, func_L00_0070C410(0x1D)) != 0;
    p->x744 = func_L00_0070C538(ws, func_L00_0070C410(0x1F)) != 0;
    p->x745 = func_L00_0070C538(ws, func_L00_0070C410(0x20)) != 0;
    p->x746 = func_L00_0070C538(ws, func_L00_0070C410(0x21)) != 0;
    p->x747 = func_L00_0070C538(ws, func_L00_0070C410(0x22)) != 0;
    p->xD0->x58->xA4(p->xD0, func_L00_0070C538(ws, func_L00_0070C410(0x2A)) != 0);
    p->x74C = p->xD0->x58->xA8(p->xD0) != 0;
    p->x748[0] = func_L00_0070C538(ws, func_L00_0070C410(0xD)) != 0;
    p->x748[1] = func_L00_0070C538(ws, func_L00_0070C410(0xB)) != 0;
    p->x748[2] = func_L00_0070C538(ws, func_L00_0070C410(0xC)) != 0;
    p->x748[3] = func_L00_0070C538(ws, func_L00_0070C410(0xE)) != 0;
    list = (s32 *)func_L00_00764E48(p->xC0->x58->xA8(p->xC0));
    for (i = 0; i < 4; i++) {
        if (list[i] == 0) {
            p->x748[i] = 1;
        }
    }
}
