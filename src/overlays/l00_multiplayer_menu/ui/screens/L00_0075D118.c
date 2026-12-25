#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern const char *text_get(s32 id);
extern void mp_widget_desc_set(void *, u32, s32, void *);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void *mp_screen_new(void *);
extern s32 func_L00_00764D70(s32);
extern s32 func_L00_00764E30(s32);
extern void mp_screen_create_widgets(void *, void *);
extern char D_004BFCC8[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    char f44[0xCC];
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    s32 f5C;
} Type6;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0x34];
    s32 f40;
    s32 f44;
    void *f48[98];
} Type3;

typedef struct {
    char pad0[0x58];
    void *f58;
    char pad5C[0x23C - 0x5C];
    s32 f23C;
    s32 f240;
    char pad244[0x24C - 0x244];
    void *f24C;
    char pad250[0x288 - 0x250];
    char f288[1];
} Type4;

static inline void init_value(Type6 *p, s32 t, s32 n) {
    p->f0 = -1;
    mp_widget_desc_set(p, 0xFFFFFFFF, 0, 0);
    p->f0 = 3;
    p->f40 = t;
    p->f44 = n;
    p->f48 = 0;
    p->f50 = 0;
    p->f4C = 1.0f;
    p->f54 = 1.0f;
    p->f58 = 0x70B6AB9E;
}

/* Constructor of the game info page: builds thirteen text rows and thirteen icons on the stack
   and passes the list of 26 to the base page setup. Returns the page. */
Type4 *func_L00_0075D118(Type4 *page) {
    Type2 r0;
    Type2 r1;
    Type2 r2;
    Type2 r3;
    Type2 r4;
    Type2 r5;
    Type2 r6;
    Type2 r7;
    Type2 r8;
    Type2 r9;
    Type2 r10;
    Type2 r11;
    Type2 r12;
    Type6 v0;
    Type6 v1;
    Type6 v2;
    Type6 v3;
    Type6 v4;
    Type6 v5;
    Type6 v6;
    Type6 v7;
    Type6 v8;
    Type6 v9;
    Type6 v10;
    Type6 v11;
    Type6 v12;
    Type3 list;
    Type3 *l;

    mp_screen_new(page);
    page->f58 = D_004BFCC8;
    page->f23C = 2;
    page->f240 = 0x43000000;
    page->f24C = page->f288;
    {
        s32 s = (s32)text_get(0x2440);
        r0.f0 = -1;
        mp_widget_desc_set(&r0, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r0, 0xFFFFFFFF, 0, 0, 0x43000032, s);
    }
    {
        s32 t = page->f240 | 0x1B;
        s32 s = (s32)text_get(0xCD5);
        r1.f0 = -1;
        mp_widget_desc_set(&r1, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r1, 0xFFFFFFFF, 0, 0, t, s);
    }
    {
        s32 u = page->f240 | 0x31;
        s32 t = page->f240 | 0x26;
        r2.f0 = -1;
        mp_widget_desc_set(&r2, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r2, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x30;
        s32 t = page->f240 | 0x25;
        r3.f0 = -1;
        mp_widget_desc_set(&r3, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r3, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2F;
        s32 t = page->f240 | 0x24;
        r4.f0 = -1;
        mp_widget_desc_set(&r4, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r4, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2E;
        s32 t = page->f240 | 0x22;
        r5.f0 = -1;
        mp_widget_desc_set(&r5, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r5, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2D;
        s32 t = page->f240 | 0x21;
        r6.f0 = -1;
        mp_widget_desc_set(&r6, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r6, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2C;
        s32 t = page->f240 | 0x20;
        r7.f0 = -1;
        mp_widget_desc_set(&r7, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r7, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2B;
        s32 t = page->f240 | 0x1F;
        r8.f0 = -1;
        mp_widget_desc_set(&r8, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r8, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x2A;
        s32 t = page->f240 | 0x1E;
        r9.f0 = -1;
        mp_widget_desc_set(&r9, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r9, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x28;
        s32 t = page->f240 | 0x1D;
        r10.f0 = -1;
        mp_widget_desc_set(&r10, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r10, 0xFFFFFFFF, u, 0, t, 0);
    }
    {
        s32 u = page->f240 | 0x27;
        s32 t = page->f240 | 0x1C;
        r11.f0 = -1;
        mp_widget_desc_set(&r11, 0xFFFFFFFF, 0, 0);
        func_L00_0071AE38(&r11, 0xFFFFFFFF, u, 0, t, 0);
    }
    r12.f0 = -1;
    mp_widget_desc_set(&r12, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(&r12, 0xFFFFFFFF, 0, 0, 0, 0);
    init_value(&v0, page->f240 | 0x23, 0x7571);
    init_value(&v1, page->f240 | 0x19, func_L00_00764D70(0));
    init_value(&v2, page->f240 | 0x18, func_L00_00764D70(1));
    init_value(&v3, page->f240 | 0x17, func_L00_00764D70(2));
    init_value(&v4, page->f240 | 0x16, func_L00_00764D70(3));
    init_value(&v5, page->f240 | 0x15, func_L00_00764D70(4));
    init_value(&v6, page->f240 | 0x14, func_L00_00764D70(5));
    init_value(&v7, page->f240 | 0x13, func_L00_00764D70(6));
    init_value(&v8, page->f240 | 0x12, func_L00_00764D70(7));
    init_value(&v9, page->f240 | 0x11, func_L00_00764E30(0));
    init_value(&v10, page->f240 | 0x10, func_L00_00764E30(1));
    init_value(&v11, page->f240 | 0xF, func_L00_00764E30(2));
    init_value(&v12, page->f240 | 0xE, func_L00_00764E30(3));
    l = &list;
    l->f0 = -1;
    mp_widget_desc_set(l, 0xFFFFFFFF, 0, 0);
    l->f40 = -1;
    list.f44 = 0x1A;
    list.f48[0] = &r0;
    list.f48[1] = &r1;
    list.f48[2] = &r2;
    list.f48[3] = &r3;
    list.f48[4] = &r4;
    list.f48[5] = &r5;
    list.f48[6] = &r6;
    list.f48[7] = &r7;
    list.f48[8] = &r8;
    list.f48[9] = &r9;
    list.f48[10] = &r10;
    list.f48[11] = &r11;
    list.f48[12] = &r12;
    list.f48[13] = &v0;
    list.f48[14] = &v1;
    list.f48[15] = &v2;
    list.f48[16] = &v3;
    list.f48[17] = &v4;
    list.f48[18] = &v5;
    list.f48[19] = &v6;
    list.f48[20] = &v7;
    list.f48[21] = &v8;
    list.f48[22] = &v9;
    list.f48[23] = &v10;
    list.f48[24] = &v11;
    list.f48[25] = &v12;
    mp_screen_create_widgets(page, l);
    return page;
}
