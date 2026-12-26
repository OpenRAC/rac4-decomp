#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_eight_toggle_screen_vtable[];

extern void mp_screen_new(void *);
extern void mp_widget_desc_set(void *, u32, s32, const char *);
extern void mp_text_row_desc_set(void *, u32, s32, const char *, s32, const char *);
extern s32 mp_eight_toggle_screen_label(s32);
extern const char *text_get(s32);
extern void mp_screen_create_widgets(void *, void *);

typedef struct {
    s32 widget_type;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    u8 pad5C[4];
} SliderDesc;

typedef struct {
    s32 f0;
    u8 pad4[0x10C];
} Widget110;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 item_count;
    void *items[96];
} ScreenDesc;

typedef struct {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 element_id_base;
    u8 pad244[8];
    void *f24C;
    u8 pad250[0x2C];
    u8 f27C;
} EightToggleScreen;

static __inline__ void init_w60(SliderDesc *w, u32 id, s32 f40, s32 f44) {
    w->widget_type = -1;
    mp_widget_desc_set(w, id, 0, NULL);
    w->widget_type = 3;
    w->f40 = f40;
    w->f44 = f44;
    w->f48 = 0;
    w->f50 = 0;
    w->f4C = 1.0f;
    w->f54 = 1.0f;
    w->f58 = 0x70B6AB9E;
}

static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, id, msg1, str1, msg2, str2);
}

static __inline__ void init_desc(ScreenDesc *d) {
    d->f0 = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
}

/* Constructs a menu screen with eight on/off sliders and four text items, and registers the
   twelve with the shared menu. */
EightToggleScreen *mp_eight_toggle_screen_construct(EightToggleScreen *menu) {
    Widget110 sp0;
    SliderDesc sp110;
    SliderDesc sp170;
    SliderDesc sp1D0;
    SliderDesc sp230;
    SliderDesc sp290;
    SliderDesc sp2F0;
    SliderDesc sp350;
    SliderDesc sp3B0;
    Widget110 sp410;
    Widget110 sp520;
    Widget110 sp630;
    ScreenDesc desc;

    mp_screen_new(menu);
    menu->f23C = 0xC;
    menu->vtable = mp_eight_toggle_screen_vtable;
    menu->element_id_base = 0x55000000;
    menu->f24C = &menu->f27C;

    init_w110(&sp0, 0xFFFFFFFFU, 0, NULL, 0x55000020, NULL);

    init_w60(&sp110, 0x14, menu->element_id_base | 0x1F, mp_eight_toggle_screen_label(0));
    init_w60(&sp170, 0x13, menu->element_id_base | 0x1E, mp_eight_toggle_screen_label(1));
    init_w60(&sp1D0, 0x12, menu->element_id_base | 0x1D, mp_eight_toggle_screen_label(2));
    init_w60(&sp230, 0x11, menu->element_id_base | 0x1C, mp_eight_toggle_screen_label(3));
    init_w60(&sp290, 0x10, menu->element_id_base | 0x1B, mp_eight_toggle_screen_label(4));
    init_w60(&sp2F0, 0xF, menu->element_id_base | 0x1A, mp_eight_toggle_screen_label(5));
    init_w60(&sp350, 0xE, menu->element_id_base | 0x19, mp_eight_toggle_screen_label(6));
    init_w60(&sp3B0, 0xD, menu->element_id_base | 0x18, mp_eight_toggle_screen_label(7));

    init_w110(&sp410, 0xFFFFFFFFU, 0, NULL, 0, text_get(0x32CA));
    init_w110(&sp520, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x17, text_get(0x32CC));
    init_w110(&sp630, 0xFFFFFFFFU, 0, NULL, menu->element_id_base | 0x16, text_get(0x177));

    init_desc(&desc);
    desc.item_count = 0xC;
    desc.items[0] = &sp0;
    desc.items[1] = &sp110;
    desc.items[2] = &sp170;
    desc.items[3] = &sp1D0;
    desc.items[4] = &sp230;
    desc.items[5] = &sp290;
    desc.items[6] = &sp2F0;
    desc.items[7] = &sp350;
    desc.items[8] = &sp3B0;
    desc.items[9] = &sp410;
    desc.items[10] = &sp520;
    desc.items[11] = &sp630;

    mp_screen_create_widgets(menu, &desc);
    return menu;
}
