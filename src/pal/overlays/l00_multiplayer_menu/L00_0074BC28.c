#include "common.h"
#include "vu0.h"

typedef struct Widget Widget;

typedef struct WidgetVtbl {
    u8 pad0[0x20];
    void (*f20)(Widget *, s32, s32);
    u8 pad24[0x24];
    void (*f48)(Widget *, f32, f32);
    u8 pad4C[0x9C];
    void (*fE8)(Widget *, const char *);
} WidgetVtbl;

struct Widget {
    u8 pad0[0x58];
    WidgetVtbl *vt;
};

typedef struct Menu_0074BC28 {
    u8 pad0[0xB0];
    Widget *xB0[108];
    s32 x260;
    s32 x264[4];
    s32 x274[4];
    s32 x284[4];
    u8 x294[4];
    u8 x298;
    u8 x299;
} Menu_0074BC28;

typedef struct Type5 {
    s8 b[0x3C];
    s32 f3C;
} Type5;

typedef struct Type6 {
    u8 pad0[0xBD];
    u8 xBD;
} Type6;

extern u8 *D_L00_0021E070;
extern Type5 D_00173868;
extern Type6 D_00171DB8;
vu0_q *D_0022134C = 0;

extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071F230(void *menu);
extern void func_L00_0074BF80(Menu_0074BC28 *self);
extern const char *func_L00_00769340(s32 identifier);
extern const char *func_L00_00769B90(s32 index);
extern void func_L00_0074CF58(void *arg0, s32 arg1);
extern void func_L00_00601990(s32 arg0, s32 arg1, s32 arg2);
extern void func_L00_0071B998(s32, s32, s32, s32, s32, s32, f32, f32, f32);

// Resets four menu slots, sets widget texts from D_L00_0021E070, scales widgets by D_00171DB8 byte 0xBD.
void func_L00_0074BC28(Menu_0074BC28 *self) {
    s32 i;
    s32 j;

    func_L00_0071BE28((s32)self, 0x11, 0xFFFFFFFF);
    func_L00_0071F230(self);
    self->x299 = D_00173868.b[0x22] != 0;
    for (i = 0; i < 4; i++) {
        self->x274[i] = 0;
        self->x294[i] = 0;
        self->x264[i] = -1;
        if (self->x299) {
            self->x284[i] = 0;
        } else {
            self->x284[i] = i;
        }
    }
    self->x264[0] = 0;
    func_L00_0074BF80(self);
    for (j = 0; j < 23; j++) {
        self->xB0[j]->vt->f20(self->xB0[j], 2, 0);
    }
    if (D_L00_0021E070[0x1A9] == 0) {
        self->x260 = 2;
    } else {
        self->x260 = 4;
    }
    self->xB0[0]->vt->fE8(self->xB0[0], func_L00_00769340(*(s16 *)(D_L00_0021E070 + 0x1A4)));
    self->xB0[1]->vt->fE8(self->xB0[1], func_L00_00769B90(D_L00_0021E070[0x1A9]));
    func_L00_0074CF58(self, *(s16 *)(D_L00_0021E070 + 0x1A4));
    func_L00_00601990(1, 1, 0x400);
    self->x298 = 0;
    func_L00_0071B998(self->x274[0], self->x284[0], 10, 500, 150, 400, vec_x(*D_0022134C), vec_y(*D_0022134C),
                      vec_z(*D_0022134C));
    if (D_00171DB8.xBD == 4 || D_00171DB8.xBD == 2) {
        self->xB0[2]->vt->f48(self->xB0[2], 0.9f, 0.9f);
        self->xB0[3]->vt->f48(self->xB0[3], 0.9f, 0.9f);
        self->xB0[4]->vt->f48(self->xB0[4], 0.9f, 0.9f);
        self->xB0[5]->vt->f48(self->xB0[5], 0.9f, 0.9f);
        self->xB0[6]->vt->f48(self->xB0[6], 0.9f, 0.9f);
    } else if (D_00171DB8.xBD == 5) {
        self->xB0[4]->vt->f48(self->xB0[4], 0.85f, 0.85f);
        self->xB0[5]->vt->f48(self->xB0[5], 0.9f, 0.9f);
    } else if (D_00171DB8.xBD == 3) {
        self->xB0[5]->vt->f48(self->xB0[5], 0.9f, 0.9f);
        self->xB0[6]->vt->f48(self->xB0[6], 0.9f, 0.9f);
        self->xB0[3]->vt->f48(self->xB0[3], 0.8f, 0.8f);
        self->xB0[4]->vt->f48(self->xB0[4], 0.9f, 0.9f);
    }
}
