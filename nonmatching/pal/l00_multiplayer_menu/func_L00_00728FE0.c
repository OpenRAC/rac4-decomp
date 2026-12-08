/* Not matched: PAL SCES_532.85.
 * BYTES 25/736 (10 words differ).
 * Only the empty-list branch before the x24(3, 0) call differs: retail loads s->xBC into $v0,
 * copies the Pair through $v1 and sets a2 = 0 in the jalr delay slot; this version uses $a3
 * and $v0 and sets a2 earlier.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00728FE0 nonmatching/pal/l00_multiplayer_menu/func_L00_00728FE0.c --diff
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct Pair {
    char *a;
    s32 b;
} Pair;

typedef struct Item {
    u8 pad0[0x1C];
    s32 x1C;
    char x20[1];
} Item;

typedef struct Grp {
    u8 pad0[4];
    s32 x4;
    Item **x8;
} Grp;

typedef struct Net {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x3D0 - 0x38];
    u8 x3D0;
    u8 pad3D1[3];
    s32 x3D4;
    u8 x3D8;
    u8 pad3D9[0x3E0 - 0x3D9];
    s32 x3E0;
    u8 pad3E4[0x3E8 - 0x3E4];
    Grp grp[1];
} Net;

typedef struct Ctx {
    u8 pad0[0x3C];
    Net *x3C;
} Ctx;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x24];
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x80 - 0x28];
    void (*x80)(VObj *, s32, void *);
    u8 pad84[0xA4 - 0x84];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0x120 - 0xAC];
    f32 (*x120)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct Self {
    u8 pad0[0xBC];
    VObj *xBC;
    u8 padC0[0x240 - 0xC0];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 pad261[0x264 - 0x261];
    s32 x264;
    s32 x268;
    s32 x26C[0x42];
    char *x374[1];
} Self;

typedef struct {
    u8 pad[0x50];
} Text;

extern char D_00220F58[];
extern Text D_003C3460[];

extern s32 func_0045E850(s32);
extern s32 func_0011AB04(char *);
extern void func_L00_0076E900(Net *);
extern void func_L00_005C2988(s32, s32, s32);
extern f32 func_L00_0069F928(s32);
extern void func_L00_00769F98(char *, Text *, s32, f32, f32, f32);

void func_L00_00728FE0(Self *s)
{
    Pair arg;
    Pair text;
    Net *net;
    Grp *g;
    Item *it;
    s32 m;
    s32 n;
    s32 i;
    s32 j;
    s32 sel;
    s32 cur;
    s32 idx;
    f32 f;

    net = ((Ctx *)D_002234A4)->x3C;
    g = NULL;
    if (net->x3D0 != 0 && net->x3D4 >= 0) {
        g = &net->grp[net->x3D4];
    }
    if (s->x260 != 0 && net->x3D8 == 0) {
        s->x264 = net->x3E0;
        func_L00_0076E900(net);
        s->x260 = 0;
    }
    if (g == NULL) return;
    if (net->x3E0 == s->x264) return;
    s->x264 = net->x3E0;
    cur = -1;
    m = 0x40;
    {
        s32 w = g->x4;
        s32 t = w < 0x41;
        if (t != 0) m = w;
    }
    s->x268 = m;
    idx = s->xBC->x58->xA8(s->xBC);
    if (idx != -1) {
        cur = s->x26C[idx];
    }
    s->x26C[0] = net->x34;
    sel = 0;
    n = 1;
    for (i = 0; i < s->x268; i++) {
        it = g->x8[i];
        if (it->x1C == s->x26C[0]) {
            s->x374[0] = it->x20;
        } else {
            s->x374[n] = it->x20;
            s->x26C[n] = it->x1C;
            n++;
        }
        if (cur == it->x1C) sel = n;
    }
    if (s->x268 > 0) {
        for (j = 0; j < s->x268; j++) {
            if (s->x374[j] != NULL) {
                func_L00_005C2988((s32)&D_003C3460[j], (s32)s->x374[j], func_0011AB04(s->x374[j]));
                f = s->xBC->x58->x120(s->xBC);
                func_L00_00769F98(s->x374[j], &D_003C3460[j], 0, f, func_L00_0069F928(s->x240 | 0x31), 0.95f);
            }
        }
        s->xBC->x58->x24(s->xBC, 4, 0);
        s->xBC->x58->x80(s->xBC, s->x268, s->x374);
        s->xBC->x58->xA4(s->xBC, sel);
    } else {
        text.a = D_00220F58;
        text.b = func_0045E850(0x101B);
        arg = text;
        s->xBC->x58->x24(s->xBC, 3, 0);
        s->xBC->x58->x80(s->xBC, 2, &arg);
        s->xBC->x58->xA4(s->xBC, sel);
    }
}
