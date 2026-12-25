#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct VTable {
    u8 pad0[0x1C];
    void (*x1C)(VObj *);
    s32 (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    s32 (*xF4)(VObj *);
    u8 padF8[0x13C - 0xF8];
    void (*x13C)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vt;
    u8 pad5C[0xA8 - 0x5C];
    u8 xA8;
    u8 xA9;
    u8 padAA[0x250 - 0xAA];
    s32 x250;
    s32 x254;
    u8 pad258[0x350 - 0x258];
    s32 x350;
};

typedef struct Obj {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xA8 - 0xA4];
    u8 xA8;
    u8 xA9;
    u8 padAA[0xB0 - 0xAA];
    VObj *w[36];
    u8 pad140[0x240 - 0x140];
    s32 x240;
    u8 pad244[0x740 - 0x244];
    VObj *x740;
    u8 x744;
    u8 x745;
    u8 pad746[0x748 - 0x746];
    s32 x748;
    s32 x74C;
    u8 x750;
    u8 x751;
    u8 x752;
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[4];
} Pairs;

typedef struct {
    u8 pad0[0x34];
    s32 *x34;
} Net;

typedef struct {
    u8 pad0[0xB4];
    VObj *xB4;
} Mgr;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

extern State D_00171DB8;
extern Net *D_002234A4;
extern s32 mp_lobby_slots[];
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern Mgr *mp_menu_manager;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern s32 func_00506000(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern char *func_0045E850(s32);
extern s32 func_L00_006A0AF8(s32, char *);
extern s32 func_L00_006A1230(s32, f32, f32);
extern void func_L00_007536A0(Obj *);
extern void *func_L00_0070DEB0(VObj *);
extern void *func_L00_0070DF20(VObj *);
extern s32 func_L00_0069FB20(s32, f32 *, f32 *);
extern void func_L00_00745850(VObj *, f32, f32);
extern void func_L00_00745F08(VObj *, s32);
extern void func_L00_007461E0(VObj *);
extern void func_00162848(u32, u32);

typedef struct Flag {
    u8 v;
} Flag;

static inline u8 isHost(void) {
    Flag r;
    s32 v = D_002234A4->x34[0];
    r.v = 0;
    if (v != -1) {
        r.v = v == mp_lobby_slots[0];
    }
    return r.v;
}

#define W(k) (p->w[k])
#define SET(k, s) W(k)->vt->x24(W(k), s, 0)

/* Opens the staging screen: builds the bottom button prompts, sets the initial state of its 36
   items (host and guest see different buttons), takes over the shared text entry widget and
   places it, and marks voice for all 10 slots off. */
void mp_staging_open(Obj *p) {
    Pairs arr;
    Pairs t;
    f32 x;
    f32 y;
    u32 i;
    u32 k;
    s32 j;
    s32 v;
    VObj *text_entry;

    func_L00_0071FC90(p, 0x4A, 0xFFFFFFFF);
    func_00506000(p->x240 | 0x3E, 0);
    func_00506000(p->x240 | 0x3F, 0);
    func_00506000(p->x240 | 0x3D, 0);
    func_L00_0071F230(p);
    libc_memset(&t.p[0], 0, 8);
    t.p[0].a = 0x4E;
    libc_memset(&t.p[1], 0, 8);
    t.p[1].a = 0x4D;
    t.p[1].b = func_0045E850(0x351B);
    libc_memset(&t.p[2], 0, 8);
    t.p[2].a = 0x4C;
    t.p[2].b = func_0045E850(0x124);
    libc_memset(&t.p[3], 0, 8);
    t.p[3].a = 0x4B;
    t.p[3].b = func_0045E850(0xCD5);
    arr = t;
    for (i = 0; i < 4; i++) {
        func_L00_006A0AF8(p->x240 | arr.p[i].a, arr.p[i].b);
    }
    for (k = 0; k < 36; k++) {
        switch (k) {
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27:
        case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35:
            SET(k, 1);
            break;
        case 10:
            W(k)->vt->x20(W(k), 2, 0);
            break;
        case 11: case 12: case 13: case 14:
            if (isHost()) {
                SET(k, 4);
            } else {
                SET(k, 0);
            }
            break;
        case 15: case 16: case 17: case 18:
            if (isHost()) {
                SET(k, 0);
            } else if (k == 15) {
                SET(k, 4);
            } else {
                SET(k, 1);
            }
            break;
        case 8: case 9:
            SET(k, 4);
            break;
        default:
            SET(k, 2);
            break;
        }
    }
    func_L00_007536A0(p);
    p->w[1]->vt->x20(p->w[1], 1, 0);
    p->w[0]->vt->x20(p->w[0], 1, 0);
    v = D_00171DB8.xBD;
    if (v == 2) {
        p->w[11]->vt->x48(p->w[11], 0.9f, 0.9f);
        p->w[12]->vt->x48(p->w[12], 0.9f, 0.9f);
        p->w[13]->vt->x48(p->w[13], 0.9f, 0.9f);
        p->w[14]->vt->x48(p->w[14], 0.9f, 0.9f);
    } else if (v == 4) {
        p->w[11]->vt->x48(p->w[11], 0.9f, 0.9f);
        p->w[12]->vt->x48(p->w[12], 0.8f, 0.8f);
        p->w[13]->vt->x48(p->w[13], 0.8f, 0.8f);
        p->w[14]->vt->x48(p->w[14], 0.9f, 0.9f);
    } else if (v == 3) {
        p->w[12]->vt->x48(p->w[12], 0.8f, 0.8f);
        p->w[13]->vt->x48(p->w[13], 0.8f, 0.8f);
        func_L00_006A1230(p->x240 | 0x4B, 0.9f, 0.9f);
        func_L00_006A1230(p->x240 | 0x4C, 0.9f, 0.9f);
    } else if (v == 5) {
        p->w[12]->vt->x48(p->w[12], 0.8f, 0.8f);
        p->w[13]->vt->x48(p->w[13], 0.95f, 0.95f);
        func_L00_006A0AF8(p->x240 | 0x4B, func_0045E850(0x23C1));
    } else {
        p->w[13]->vt->x48(p->w[13], 0.95f, 0.95f);
    }
    D_00220AD1 = 0;
    D_00220AD0 = 1;
    func_L00_0070DEB0(p->w[0]);
    func_L00_0070DF20(0);
    text_entry = mp_menu_manager->xB4;
    p->x740 = text_entry;
    p->x744 = text_entry->xA8;
    p->x745 = text_entry->xA9;
    p->x748 = text_entry->x250;
    p->x74C = text_entry->x254;
    text_entry->xA8 = p->xA8;
    {
        u8 b = p->xA9;
        p->x740->xA9 = b;
    }
    p->x740->vt->x13C(p->x740);
    func_L00_0069FB20(p->x240 | 0x17, &x, &y);
    func_L00_00745850(p->x740, x, y);
    func_L00_00745F08(p->x740, p->w[9]->vt->xF4(p->w[9]));
    p->x740->x350 = 0x3F;
    func_L00_007461E0(p->x740);
    p->x750 = 0;
    p->x751 = 0;
    p->x740->vt->x1C(p->x740);
    for (j = 0; j < 10; j++) {
        func_00162848(j, 0);
    }
    p->x752 = 0;
    p->xA0 = 0x1B;
}
