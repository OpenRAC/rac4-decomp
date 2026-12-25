#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x58];
    u8 *f58;
    u8 pad1[0x23C - 0x5C];
    s32 f23C;
    s32 f240;
    u8 pad2[0x24C - 0x244];
    s32 f24C;
} Type1;

typedef struct {
    s32 f0[0x11];
    s32 count;
    s32 *items[6];
    u8 pad[0x1D0 - 0x60];
} Lists;

extern void mp_widget_desc_set(void *arg0, u32 arg1, s32 arg2, char *arg3);
extern void func_L00_0071AE38(void *record, u32 param_a, s32 param_b, s32 text_a, s32 param_c, s32 text_b);
extern void *mp_screen_new(void *arg0);
extern void mp_screen_create_widgets(void *, void *);
extern u8 D_004BA0D8[];

/* Constructs a screen with six buttons: sets its vtable, color base and widget memory, builds
   the descriptors and creates the widgets. */
void *func_L00_0071C1C8(Type1 *screen) {
    s32 l0[0x44];
    s32 l1[0x44];
    s32 l2[0x44];
    s32 l3[0x44];
    s32 l4[0x44];
    s32 l5[0x44];
    Lists lists;
    Lists *lp;
    s32 t1, a1, b1;
    s32 t2, a2, b2;
    s32 t3, a3, b3;
    s32 t4, a4, b4;
    s32 t5, a5, b5;

    mp_screen_new(screen);
    screen->f58 = D_004BA0D8;
    screen->f23C = 2;
    screen->f240 = 0x43000000;
    screen->f24C = (s32) ((u8 *) screen + 0x27C);
    l0[0] = -1;
    mp_widget_desc_set(l0, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l0, 0xFFFFFFFF, 0x43000031, 0, 0x43000026, 0);
    t1 = screen->f240;
    l1[0] = -1;
    a1 = t1 | 0x30;
    b1 = t1 | 0x25;
    mp_widget_desc_set(l1, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l1, 0xFFFFFFFF, a1, 0, b1, 0);
    t2 = screen->f240;
    l2[0] = -1;
    a2 = t2 | 0x2F;
    b2 = t2 | 0x24;
    mp_widget_desc_set(l2, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l2, 0xFFFFFFFF, a2, 0, b2, 0);
    t3 = screen->f240;
    l3[0] = -1;
    a3 = t3 | 0x2E;
    b3 = t3 | 0x22;
    mp_widget_desc_set(l3, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l3, 0xFFFFFFFF, a3, 0, b3, 0);
    t4 = screen->f240;
    l4[0] = -1;
    a4 = t4 | 0x2D;
    b4 = t4 | 0x21;
    mp_widget_desc_set(l4, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l4, 0xFFFFFFFF, a4, 0, b4, 0);
    t5 = screen->f240;
    l5[0] = -1;
    a5 = t5 | 0x2C;
    b5 = t5 | 0x20;
    mp_widget_desc_set(l5, 0xFFFFFFFF, 0, 0);
    func_L00_0071AE38(l5, 0xFFFFFFFF, a5, 0, b5, 0);
    lp = &lists;
    lists.f0[0] = -1;
    mp_widget_desc_set(lp, 0xFFFFFFFF, 0, 0);
    lp->f0[0x10] = -1;
    lists.count = 6;
    lists.items[0] = l0;
    lists.items[1] = l1;
    lists.items[2] = l2;
    lists.items[3] = l3;
    lists.items[4] = l4;
    lists.items[5] = l5;
    mp_screen_create_widgets(screen, lp);
    return screen;
}
