#include "common.h"
#include "vu0.h"
#include "names/resident_data.h"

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

extern u8 *match_setup_l00;
extern Type5 net_game_settings;
extern Type6 D_00171D38;
extern vu0_q D_004EC4B0[];
vu0_q *D_L00_00221284 = D_004EC4B0;

extern void func_L00_00717B50(f32 x, f32 y, f32 z, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071B3C8(void *menu);
extern void func_L00_007473D0(Menu_0074BC28 *self);
extern const char *func_L00_00764330(s32 identifier);
extern const char *func_L00_00764B80(s32 index);
extern void func_L00_007483A8(void *arg0, s32 arg1);
extern void func_L00_005FED90(s32 arg0, s32 arg1, s32 arg2);

// Resets four menu slots, sets widget texts from `match_setup_l00`, scales widgets by D_00171D38 byte 0xBD.
void func_L00_00747140(Menu_0074BC28 *self) {
    s32 i;
    s32 j;

    func_L00_0071BE28((s32)self, 0x11, 0xFFFFFFFF);
    func_L00_0071B3C8(self);
    self->x299 = net_game_settings.b[0x22] != 0;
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
    func_L00_007473D0(self);
    for (j = 0; j < 23; j++) {
        self->xB0[j]->vt->f20(self->xB0[j], 2, 0);
    }
    if (match_setup_l00[0x1A9] == 0) {
        self->x260 = 2;
    } else {
        self->x260 = 4;
    }
    self->xB0[0]->vt->fE8(self->xB0[0], func_L00_00764330(*(s16 *)(match_setup_l00 + 0x1A4)));
    self->xB0[1]->vt->fE8(self->xB0[1], func_L00_00764B80(match_setup_l00[0x1A9]));
    func_L00_007483A8(self, *(s16 *)(match_setup_l00 + 0x1A4));
    func_L00_005FED90(1, 1, 0x400);
    self->x298 = 0;
    func_L00_00717B50(vec_x(*D_L00_00221284), vec_y(*D_L00_00221284), vec_z(*D_L00_00221284),
                      self->x274[0], self->x284[0], 10, 500, 150, 400);
    if (D_00171D38.xBD == 4 || D_00171D38.xBD == 2) {
        self->xB0[2]->vt->f48(self->xB0[2], 0.9f, 0.9f);
        self->xB0[3]->vt->f48(self->xB0[3], 0.9f, 0.9f);
        self->xB0[4]->vt->f48(self->xB0[4], 0.9f, 0.9f);
        self->xB0[5]->vt->f48(self->xB0[5], 0.9f, 0.9f);
        self->xB0[6]->vt->f48(self->xB0[6], 0.9f, 0.9f);
    }
}
