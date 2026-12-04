#include "common.h"

typedef struct Widget Widget;
typedef struct Menu Menu;
typedef struct WidgetVt {
    u8 pad0[0x20];
    s32 (*x20)(Widget *, s32, s32);
} WidgetVt;
struct Widget {
    u8 pad0[0xC];
    Menu *xC;
    u8 pad10[0x58 - 0x10];
    WidgetVt *vt;
};

typedef struct Item {
    s32 type;
} Item;

typedef struct Desc {
    u8 pad0[0x44];
    s32 x44;
    Item *x48[1];
} Desc;

struct Menu {
    u8 pad0[0xAC];
    s32 xAC;
    Widget *xB0[(0x244 - 0xB0) / 4];
    u8 *x244;
    s32 x248;
    u8 *x24C;
};

extern void *func_0015DB90(u32, void *);
extern Widget *func_L00_007145A8(void *, Desc *);
extern Widget *func_L00_00714AD8(void *, Desc *);
extern Widget *func_L00_00714EC8(void *, Desc *);
extern Widget *func_L00_00715438(void *, Desc *);
extern Widget *func_L00_00715ED8(void *, Desc *);
extern Widget *func_L00_00715D48(void *, Desc *);
extern Widget *func_L00_007163D8(void *, Desc *);
extern Widget *func_L00_00717260(void *, Desc *);
extern Widget *func_L00_007181D0(void *, Desc *);
extern Widget *func_L00_007170C0(void *, Desc *);
extern Widget *func_L00_00718850(void *, Desc *);
extern Widget *func_L00_00718C48(void *, Desc *);
extern Widget *func_L00_0071A670(void *, Desc *);
extern Widget *func_L00_00719558(void *, Desc *);
extern s32 func_L00_0071F5D0(Menu *);
extern void func_L00_0071F750(Menu *, s32, s32);

void func_L00_0071EE50(Menu *self, Desc *d) {
    u8 *mem;
    void *p;
    Widget *w;
    s32 i;

    mem = self->x24C;
    self->xAC = d->x44;
    for (i = 0; i < self->xAC; i++) {
        if (d->x48[i]->type == -1) {
            p = func_0015DB90(0x5C, mem);
            mem += 0x5C;
            w = func_L00_007145A8(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 0) {
            p = func_0015DB90(0x60, mem);
            mem += 0x60;
            w = func_L00_00714AD8(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 1) {
            p = func_0015DB90(0x74, mem);
            mem += 0x74;
            w = func_L00_00714EC8(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 2) {
            p = func_0015DB90(0x14B0, mem);
            mem += 0x14B0;
            w = func_L00_00715438(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 4) {
            p = func_0015DB90(0x80, mem);
            mem += 0x80;
            w = func_L00_00715ED8(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (d->x48[i]->type == 3) {
            p = func_0015DB90(0x7C, mem);
            mem += 0x7C;
            w = func_L00_00715D48(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (d->x48[i]->type == 5) {
            p = func_0015DB90(0x534, mem);
            mem += 0x534;
            w = func_L00_007163D8(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 7) {
            p = func_0015DB90(0x10E98, mem);
            w = func_L00_00717260(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
            mem += 0x10E98;
        } else if (d->x48[i]->type == 8) {
            p = func_0015DB90(0xAC, mem);
            mem += 0xAC;
            w = func_L00_007181D0(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 6) {
            p = func_0015DB90(0x60, mem);
            mem += 0x60;
            w = func_L00_007170C0(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (d->x48[i]->type == 9) {
            p = func_0015DB90(0x80, mem);
            mem += 0x80;
            w = func_L00_00718850(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 10) {
            p = func_0015DB90(0x138, mem);
            mem += 0x138;
            w = func_L00_00718C48(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 2, 0);
        } else if (d->x48[i]->type == 11) {
            p = func_0015DB90(0x4A0, mem);
            mem += 0x4A0;
            w = func_L00_0071A670(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        } else if (d->x48[i]->type == 12) {
            p = func_0015DB90(0xF84, mem);
            mem += 0xF84;
            w = func_L00_00719558(p, d->x48[i]);
            self->xB0[i] = w;
            w->vt->x20(w, 4, 0);
        }
        self->xB0[i]->xC = self;
    }
    self->x244 = mem;
    self->x248 = mem - self->x24C;
    func_L00_0071F750(self, func_L00_0071F5D0(self), 0);
}
