#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern u8 D_004BAA48[];
extern u8 D_00220E40[];

extern void mp_screen_new(void*);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void*, u32, s32, void*);
extern void func_L00_0071AE38(void*, u32, s32, void*, s32, void*);
extern void* text_get(s32);
extern void mp_screen_create_widgets(void*, void*);

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    u8 pad5C[4];
} W60;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
} W40;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    void* f40;
    void* f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    void* f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} W70;

typedef struct {
    s32 f0;
    u8 pad4[0x10C];
} W110;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    void* f48;
    void* f4C[17];
    u8 pad90[0x140];
} Desc;

typedef struct {
    u8 pad0[0x58];
    void* f58;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 f240;
    u8 pad244[8];
    void* f24C;
    u8 pad250[0x144];
    u8 f394;
} Arg0;

static __inline__ void init_w60(W60* w, u32 a1, s32 a2, s32 a3, s32 a4, f32 a5, s32 a6, f32 a7, s32 a8) {
    w->f0 = -1;
    mp_widget_desc_set(w, a1, 0, NULL);
    w->f40 = a2;
    w->f44 = a3;
    w->f48 = a4;
    w->f4C = a5;
    w->f50 = a6;
    w->f54 = a7;
    w->f58 = a8;
    w->f0 = 3;
}

static __inline__ void init_w110(W110* w, u32 a1, s32 a2, void* a3, s32 a4, void* a5) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    func_L00_0071AE38(w, a1, a2, a3, a4, a5);
}

static __inline__ void init_w70(W70* w, void* a1, void* a2, s32 a3, void* a4) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->f0 = 7;
    w->f40 = a1;
    w->f44 = a2;
    w->f48 = a3;
    w->f54 = a4;
    w->f4C = 0;
    w->f50 = 0;
    w->f58 = 0;
    w->f5C = 0;
    w->f60 = -1;
    w->f64 = 0;
}

static __inline__ void init_w40(W40* w, u32 a1, s32 a2, void* a3) {
    w->f0 = -1;
    mp_widget_desc_set(w, a1, a2, a3);
    w->f0 = 0;
}

static __inline__ void init_desc(Desc* d) {
    d->f0 = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
    d->f44 = 0;
}

/* Constructs the clan screen: a header, a selector of six, several buttons and text rows, then
   creates the widgets. */
void* func_L00_00720720(Arg0* screen) {
    W60 w0;
    W110 w60;
    W110 w170;
    W110 w280;

    mp_screen_new(screen);
    screen->f240 = 0x38000000;
    screen->f23C = 8;
    screen->f24C = &screen->f394;
    screen->f58 = D_004BAA48;

    init_w60(&w0, 0x2C, 0x3800002B, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_w110(&w60, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x47, D_00220E40);
    init_w110(&w170, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x46, text_get(0xFC6));
    init_w110(&w280, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x45, text_get(0xFC6));

    {
        s32 arr390[6] = {
            screen->f240 | 0x43,
            screen->f240 | 0x42,
            screen->f240 | 0x41,
            screen->f240 | 0x40,
            screen->f240 | 0x3F,
            screen->f240 | 0x3E,
        };
        s32 arr3B0[6] = { 36, 35, 34, 33, 32, 31 };
        W70 w3D0;
        W110 w440;
        W110 w550;
        W110 w660;
        W110 w770;
        W110 w880;
        W40 w990;
        W40 w9D0;
        W40 wA10;
        W110 wA50;
        W110 wB60;
        W110 wC70;
        W110 wD80;
        W110 wE90;
        Desc desc;

        init_w70(&w3D0, arr390, arr3B0, 6, text_get(0x101B));
        init_w110(&w440, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x44, text_get(0x1654));
        init_w110(&w550, 9, screen->f240 | 0x3D, text_get(0x1101), screen->f240 | 0x39, NULL);
        init_w110(&w660, 8, screen->f240 | 0x3C, text_get(0x1334), screen->f240 | 0x38, NULL);
        init_w110(&w770, 7, screen->f240 | 0x3B, text_get(0x1336), screen->f240 | 0x37, NULL);
        init_w110(&w880, 6, screen->f240 | 0x3A, text_get(0x3116), screen->f240 | 0x36, NULL);
        init_w40(&w990, 0x13, screen->f240 | 0x35, text_get(0x1171));
        init_w40(&w9D0, 0xF, screen->f240 | 0x34, text_get(0x3118));
        init_w40(&wA10, 0xB, screen->f240 | 0x33, text_get(0x1395));
        init_w110(&wA50, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x32, text_get(0x3119));
        init_w110(&wB60, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x31, text_get(0x23C5));
        init_w110(&wC70, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x30, text_get(0x23BF));
        init_w110(&wD80, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x2F, text_get(0x124));
        init_w110(&wE90, 0xFFFFFFFFU, 0, NULL, screen->f240 | 0x2E, text_get(0xCD5));

        init_desc(&desc);
        desc.f44 = 0x12;
        desc.f48 = &w0;
        desc.f4C[0] = &w60;
        desc.f4C[1] = &w280;
        desc.f4C[2] = &w3D0;
        desc.f4C[3] = &w170;
        desc.f4C[4] = &w440;
        desc.f4C[5] = &w550;
        desc.f4C[6] = &w660;
        desc.f4C[7] = &w770;
        desc.f4C[8] = &w880;
        desc.f4C[9] = &w990;
        desc.f4C[10] = &w9D0;
        desc.f4C[11] = &wA10;
        desc.f4C[12] = &wA50;
        desc.f4C[13] = &wB60;
        desc.f4C[14] = &wC70;
        desc.f4C[15] = &wD80;
        desc.f4C[16] = &wE90;

        mp_screen_create_widgets(screen, &desc);
    }

    return screen;
}
