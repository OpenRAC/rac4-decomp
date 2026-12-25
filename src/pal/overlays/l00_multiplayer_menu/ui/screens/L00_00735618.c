#include "common.h"
#include "names/pal/level_00.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
    VObj *xC4;
    VObj *xC8;
    u8 padCC[0x240 - 0xCC];
    s32 x240;
} Obj;

typedef struct Object Object;
typedef struct {
    char pad[0x14];
    s32 (*isType)(Object *, u32);
} OVTable;
struct Object {
    char pad[8];
    OVTable *vtable;
};

typedef struct {
    s32 pad;
    char *table;
} Manager;

extern Manager gui_manager_level[];
extern u32 D_0022052C;
extern s32 D_002234C8;
s32 D_002234CC = 0;
extern s32 D_00223390;
extern s32 D_00223394;
extern u8 D_01F0C890[];
extern u8 D_001C20C0[];
extern u8 D_00171E75[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_00602648(void);
extern void func_00489E20(void);
extern s32 func_00126A90(void);
extern s32 func_00126A30(s32, s32);
extern s32 func_L00_005667C0(s32);
extern Manager *func_00502150(void);
extern Object *func_00501658(void *, u32);
extern void func_00163550(s32 repeat);
extern u32 func_001638B0(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void *func_004A37A8(s32);
extern s32 func_004A3AF0(void *, s32, s32);
extern void func_0050EE58(Object *, void *);
extern s32 func_00506000(s32, s32);
extern s32 func_L00_006A0DB8__pal(s32 handle, u32 resource);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);

static inline Manager *getManager(void)
{
    Manager *p = gui_manager_level;
    if (p->table)
        return p;
    return func_00502150();
}
static inline Object *valid(Object *p)
{
    if (p && p->vtable->isType(p, D_0022052C))
        return p;
    return 0;
}
static inline Object *getTyped(Obj *o)
{
    Manager *m = getManager();
    char *state = m->table;
    void *table = 0;
    if (state)
        table = *(void **)(state + (*(s32 *)(state + 0x14) << 2));
    return valid(func_00501658(table, o->x240 | 0xC));
}

void func_L00_00735618(Obj *p) {
    s32 h;
    s32 base;
    Object *o;
    u8 *s;

    func_L00_0071FC90(p, 0x11, 0xFFFFFFFF);
    func_L00_0071F230(p);
    func_L00_00602648();
    func_00489E20();
    h = func_00126A90();
    D_002234C8 = 0;
    D_002234CC = func_00126A30(h, 0x60);
    func_L00_005667C0(h);
    base = (s32)D_01F0C890 & ~0x3F;
    D_00223394 = base + 0x4000;
    D_00223390 = base;
    o = getTyped(p);
    s = D_001C20C0;
    if (*(s32 *)(s + 0xB8BC) != 0) {
        func_00163550(1);
        func_001638B0(0, D_00223390, *(s32 *)(s + 0xB8B8) + *(s32 *)(s + 0xB444), *(s32 *)(s + 0xB8BC), 0, 0, 0);
        func_004A3AF0(func_004A37A8(1), D_00223390, D_00223394);
    } else {
        func_004A3AF0(func_004A37A8(1), 0, 0);
    }
    func_0050EE58(o, func_004A37A8(1));
    p->xB0->x58->x20(p->xB0, 1, 0);
    p->xB4->x58->x20(p->xB4, 1, 0);
    p->xB8->x58->x20(p->xB8, 1, 0);
    if (D_00171E75[0] == 3) {
        f32 sc = 0.74f;
        p->xB8->x58->x48(p->xB8, sc, sc);
    }
    p->xBC->x58->x20(p->xBC, 2, 0);
    p->xC0->x58->x20(p->xC0, 2, 0);
    p->xC4->x58->x20(p->xC4, 1, 0);
    p->xC8->x58->x20(p->xC8, 2, 0);
    func_00506000(p->x240 | 0xB, 0);
    func_00506000(p->x240 | 0x7, 0);
    func_00506000(p->x240 | 0x8, 0);
    func_00506000(p->x240 | 0x6, 0);
    func_00506000(p->x240 | 0x3, 0);
    func_00506000(p->x240 | 0x2, 0);
    func_00506000(p->x240 | 0x5, 0);
    func_00506000(p->x240 | 0x4, 0);
    func_L00_006A0DB8__pal(p->x240 | 0xC, 1);
    func_L00_0071FD20(p, 0x20, 2, 0xF, 0x10);
}
