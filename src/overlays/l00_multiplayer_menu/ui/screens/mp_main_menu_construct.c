#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 D_004BEAB0[];
extern u8 mp_main_menu_blank_text[];

extern void mp_screen_new(void*);
extern void mp_game_settings_construct(void*);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void*, u32, s32, void*);
extern void mp_text_row_desc_set(void*, u32, s32, void*, s32, void*);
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
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 f60;
    u8 pad61[0xF];
} W70A;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    void* f48;
    s32 f4C;
    s32 f50;
    u8 pad54[0xC];
} W60B;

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
} W70B;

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
    void* f4C[16];
    u8 pad8C[0x144];
} WidgetListDesc;

typedef struct {
    u8 pad0[0x58];
    void* vtable;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 element_id_base;
    u8 pad244[8];
    void* f24C;
    u8 pad250[0x28];
    u8 game_settings_menu;
    u8 pad279[0x286F];
    u8 f2AE8;
    u8 pad2AE9[3];
    u8 f2AEC;
} MpMainMenu;

static __inline__ void init_w60(W60* w, u32 a1, s32 a2, s32 a3, s32 a4, f32 a5, s32 a6, f32 a7, s32 a8) {
    w->f0 = -1;
    mp_widget_desc_set(w, a1, 0, NULL);
    w->f0 = 3;
    w->f40 = a2;
    w->f44 = a3;
    w->f48 = a4;
    w->f4C = a5;
    w->f50 = a6;
    w->f54 = a7;
    w->f58 = a8;
}

static __inline__ void init_w110(W110* w, u32 a1, s32 a2, void* a3, s32 a4, void* a5) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, a1, a2, a3, a4, a5);
}

static __inline__ void init_w40(W40* w, u32 a1, s32 a2, void* a3) {
    w->f0 = -1;
    mp_widget_desc_set(w, a1, a2, a3);
    w->f0 = 0;
}

static __inline__ void init_w70a(W70A* w, u32 a1, s32 a2, void* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    w->f0 = -1;
    mp_widget_desc_set(w, a1, a2, a3);
    w->f40 = a4;
    w->f0 = 8;
    w->f4C = a5;
    w->f44 = a7;
    w->f48 = a8;
    w->f50 = a6;
    w->f54 = -1;
    w->f5C = -1;
    w->f58 = -1;
    w->f60 = 0;
}

static __inline__ void init_w60b(W60B* w, s32 a1, s32 a2, void* a3) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->f40 = a1;
    w->f0 = 0xC;
    w->f44 = a2;
    w->f48 = a3;
    w->f4C = 0;
    w->f50 = 0;
}

static __inline__ void init_w70b(W70B* w, void* a1, void* a2, s32 a3, void* a4) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    w->f0 = 7;
    w->f48 = a3;
    w->f40 = a1;
    w->f44 = a2;
    w->f54 = a4;
    w->f4C = 0;
    w->f50 = 0;
    w->f58 = 0;
    w->f5C = 0;
    w->f60 = -1;
    w->f64 = 0;
}

static __inline__ void init_desc(WidgetListDesc* d) {
    d->f0 = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
    d->f44 = 0;
}

/* Builds a screen with a slider, seven buttons, a number, a group, a picker and several text
   items, then hands them to the menu builder. Returns the screen. */
void* mp_main_menu_construct(MpMainMenu* menu) {
    W60 w0;
    W110 w60;
    W40 w170;
    W40 w1B0;
    W40 w1F0;
    W40 w230;
    W40 w270;
    W40 w2B0;
    W40 w2F0;
    W70A w330;

    mp_screen_new(menu);
    menu->vtable = D_004BEAB0;
    mp_game_settings_construct(&menu->game_settings_menu);
    menu->f2AE8 = 0;
    menu->f23C = 0x19;
    menu->element_id_base = 0x4A000000;
    menu->f24C = &menu->f2AEC;

    init_w60(&w0, 0x26, 0x4A000025, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_w110(&w60, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x3F, mp_main_menu_blank_text);
    init_w40(&w170, 0x20, menu->element_id_base | 0x3E, text_get(0x10DA));
    init_w40(&w1B0, 0x1F, menu->element_id_base | 0x3D, text_get(0xF82));
    init_w40(&w1F0, 0x1E, menu->element_id_base | 0x3C, text_get(0xF65));
    init_w40(&w230, 0x1D, menu->element_id_base | 0x3B, text_get(0xF66));
    init_w40(&w270, 0x1C, menu->element_id_base | 0x3A, text_get(0xF67));
    init_w40(&w2B0, 0x1B, menu->element_id_base | 0x39, text_get(0xF68));
    init_w40(&w2F0, 0x1A, menu->element_id_base | 0x38, text_get(0x2421));
    init_w70a(&w330, 0x18, menu->element_id_base | 0x36, text_get(0x1005), menu->element_id_base | 0x35, 2, 1, 1, 1);

    {
        s32 arr3A0[3] = {
            menu->element_id_base | 0x34,
            menu->element_id_base | 0x33,
            menu->element_id_base | 0x32,
        };
        W60B w3C0;
        W110 w420;

        init_w60b(&w3C0, menu->element_id_base | 0x13, 3, arr3A0);
        init_w110(&w420, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x31, text_get(0x117E));

        {
            s32 arr530[4] = {
                menu->element_id_base | 0x30,
                menu->element_id_base | 0x2F,
                menu->element_id_base | 0x2E,
                menu->element_id_base | 0x2D,
            };
            s32 arr540[4] = { 14, 13, 12, 11 };
            W70B w550;
            W110 w5C0;
            W110 w6D0;
            W110 w7E0;
            W110 w8F0;
            WidgetListDesc desc;

            init_w70b(&w550, arr530, arr540, 4, text_get(0x101A));
            init_w110(&w5C0, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x2C, text_get(0xF5B));
            init_w110(&w6D0, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x2A, text_get(0x23C6));
            init_w110(&w7E0, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x2B, text_get(0x23C5));
            init_w110(&w8F0, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x28, text_get(0x18D5));

            init_desc(&desc);
            desc.f44 = 0x11;
            desc.f48 = &w0;
            desc.f4C[0] = &w60;
            desc.f4C[1] = &w170;
            desc.f4C[2] = &w1B0;
            desc.f4C[3] = &w1F0;
            desc.f4C[4] = &w230;
            desc.f4C[5] = &w270;
            desc.f4C[6] = &w2B0;
            desc.f4C[7] = &w2F0;
            desc.f4C[8] = &w330;
            desc.f4C[9] = &w3C0;
            desc.f4C[10] = &w420;
            desc.f4C[11] = &w550;
            desc.f4C[12] = &w5C0;
            desc.f4C[13] = &w7E0;
            desc.f4C[14] = &w6D0;
            desc.f4C[15] = &w8F0;

            mp_screen_create_widgets(menu, &desc);
        }
    }

    return menu;
}
