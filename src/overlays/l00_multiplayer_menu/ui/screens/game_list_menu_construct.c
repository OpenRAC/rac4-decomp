#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget40 {
    s32 f0;
    u8 pad4[0x3C];
} Widget40;

typedef struct Widget50 {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    const char **f48;
    s32 f4C;
} Widget50;

typedef struct Widget60 {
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
} Widget60;

typedef struct Widget70 {
    s32 f0;
    u8 pad4[0x3C];
    s32 *f40;
    s32 *f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    const char *f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} Widget70;

typedef struct Slider70 {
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
} Slider70;

typedef struct Widget110 {
    s32 f0;
    u8 pad4[0x10C];
} Widget110;

typedef struct GameListLayout {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    void *f48[98];
} GameListLayout;

typedef struct GameListMenuInit {
    u8 pad0[0x58];
    void *vtable;
    u8 pad5C[0x1DC];
    u32 f238;
    s32 f23C;
    s32 gui_id_base;
    u8 pad244[8];
    void *f24C;
    u8 pad250[0x10];
    s32 filters[0x119];
    u8 filters_ready;
    u8 pad6C5[0x129B];
    u8 f1960;
} GameListMenuInit;

extern void mp_screen_new(GameListMenuInit *);
extern s32 mp_game_settings_construct(void *);
extern s32 func_L00_00764E60(void);
extern void mp_widget_desc_set(void *, u32, s32, const char *);
extern void mp_text_row_desc_set(void *, u32, s32, const char *, s32, const char *);
extern const char *text_get(s32);
extern s32 *mp_map_names_get(void);
extern s32 mp_map_count(void);
extern void mp_screen_create_widgets(GameListMenuInit *, GameListLayout *);

extern u32 game_list_menu_vtable_l00[];
extern char game_list_blank_text[];

static __inline__ void init_w40(Widget40 *w, u32 id, s32 msg, const char *str) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, msg, str);
    w->f0 = 0;
}

static __inline__ void init_w50(Widget50 *w, u32 id, s32 msg, const char *str, s32 f40, s32 n, const char **names, s32 f4C) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, msg, str);
    w->f0 = 2;
    w->f40 = f40;
    w->f44 = n;
    w->f48 = names;
    w->f4C = f4C;
}

static __inline__ void init_w60(Widget60 *w, u32 id, s32 f40, s32 f44, s32 f48, f32 f4C, s32 f50, f32 f54, s32 f58) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, 0, NULL);
    w->f0 = 3;
    w->f40 = f40;
    w->f44 = f44;
    w->f48 = f48;
    w->f50 = f50;
    w->f4C = f4C;
    w->f54 = f54;
    w->f58 = f58;
}

static __inline__ void init_w70(Widget70 *w, const char *title, s32 *a, s32 *b, s32 n, const char *str) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, title);
    w->f0 = 7;
    w->f40 = a;
    w->f44 = b;
    w->f48 = n;
    w->f4C = 0;
    w->f50 = 0;
    w->f54 = str;
    w->f58 = 0;
    w->f5C = 0;
    w->f60 = -1;
    w->f64 = 0;
}

static __inline__ void init_slider(Slider70 *w, u32 id, s32 msg, const char *str, s32 f40, s32 f4C, s32 f50, s32 f44, s32 f48, s32 f54) {
    w->f0 = -1;
    mp_widget_desc_set(w, id, msg, str);
    w->f40 = f40;
    w->f0 = 8;
    w->f44 = f44;
    w->f48 = f48;
    w->f4C = f4C;
    w->f50 = f50;
    w->f54 = f54;
    w->f5C = -1;
    w->f58 = -1;
    w->f60 = 0;
}

static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->f0 = -1;
    mp_widget_desc_set(w, 0xFFFFFFFFU, 0, NULL);
    mp_text_row_desc_set(w, id, msg1, str1, msg2, str2);
}

static __inline__ void init_desc(GameListLayout *d) {
    d->f0 = -1;
    mp_widget_desc_set(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
    d->f44 = 0;
}

/* Builds the game list screen: the filter selectors (game type, map and rules), the list
   columns, the detail texts and the buttons, 23 entries in all. */
GameListMenuInit *game_list_menu_construct(GameListMenuInit *menu) {
    Widget60 w0;
    Widget110 w1;
    Widget110 w2;
    Widget110 w3;

    mp_screen_new(menu);
    menu->vtable = game_list_menu_vtable_l00;
    mp_game_settings_construct(menu->filters);
    menu->f238 = 0xFFFFFFFF;
    menu->f23C = 0x12;
    menu->gui_id_base = 0x41000000;
    menu->f24C = &menu->f1960;

    init_w60(&w0, 0x36, 0x41000035, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_w110(&w1, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x60, game_list_blank_text);
    init_w110(&w2, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x5F, text_get(0x23FC));
    init_w110(&w3, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x5E, text_get(0x23FD));

    {
        const char *type_names[6] = {
            text_get(0xFBF),
            text_get(0x2EA1),
            text_get(0x2EC7),
            text_get(0x2EC8),
            text_get(0x10E2),
            text_get(0x2EA2),
        };
        Widget50 type_filter;
        s32 *map_names;
        s32 map_count;
        s32 i;

        init_w50(&type_filter, 0x30, menu->gui_id_base | 0x5D, text_get(0xFEA), menu->gui_id_base | 0x58, 6, type_names, 0);

        map_names = mp_map_names_get();
        map_count = mp_map_count();
        {
            const char *map_choices[map_count + 1];
            Widget50 map_filter;

            map_choices[0] = text_get(0xFBF);
            for (i = 0; i < map_count; i++) {
                map_choices[i + 1] = (const char *)map_names[i];
            }
            init_w50(&map_filter, 0x2F, menu->gui_id_base | 0x5C, text_get(0xFBA), menu->gui_id_base | 0x57,
                     sizeof(map_choices) / sizeof(map_choices[0]), map_choices, 0);
            {
                const char *names6[3] = { text_get(0xFBF), text_get(0xF3F), text_get(0xF3E) };
                Widget50 w6;
                Slider70 w7;

                init_w50(&w6, 0x2E, menu->gui_id_base | 0x5B, text_get(0xF41), menu->gui_id_base | 0x56, 3, names6, 0);
                init_slider(&w7, 0x2D, menu->gui_id_base | 0x5A, text_get(0x160B), menu->gui_id_base | 0x55, 10, 1, 0, 0, 0xFBF);
                {
                    const char *names8[2] = { text_get(0x102C), text_get(0x102B) };
                    Widget50 w8;
                    Widget40 w9;

                    init_w50(&w8, 0x2C, menu->gui_id_base | 0x59, text_get(0x3528), menu->gui_id_base | 0x54, 2, names8, 1);
                    init_w40(&w9, 0x26, menu->gui_id_base | 0x53, text_get(0x10E9));
                    {
                        s32 ids10[6] = {
                            menu->gui_id_base | 0x51, menu->gui_id_base | 0x50, menu->gui_id_base | 0x4F,
                            menu->gui_id_base | 0x4E, menu->gui_id_base | 0x4C, menu->gui_id_base | 0x4D,
                        };
                        s32 pos10[6] = { 33, 32, 31, 30, 29, 28 };
                        Widget70 w10;

                        init_w70(&w10, text_get(0x10EA), ids10, pos10, 6, text_get(0x1016));
                        {
                            s32 ids11[6] = {
                                menu->gui_id_base | 0x4B, menu->gui_id_base | 0x4A, menu->gui_id_base | 0x49,
                                menu->gui_id_base | 0x48, menu->gui_id_base | 0x47, menu->gui_id_base | 0x46,
                            };
                            Widget70 w11;
                            Widget110 w12;
                            Widget110 w13;
                            Widget110 w14;
                            Widget60 w15;
                            Widget40 w16;
                            Widget40 w17;
                            Widget110 w18;
                            Widget110 w19;
                            Widget110 w20;
                            Widget110 w21;
                            Widget110 w22;
                            GameListLayout layout;

                            init_w70(&w11, text_get(0x10EA), ids11, NULL, 6, NULL);
                            init_w110(&w12, 0xFFFFFFFFU, menu->gui_id_base | 0x44, text_get(0x23EA), menu->gui_id_base | 0x41, NULL);
                            init_w110(&w13, 0xFFFFFFFFU, menu->gui_id_base | 0x43, text_get(0x23EB), menu->gui_id_base | 0x40, NULL);
                            init_w110(&w14, 0xFFFFFFFFU, menu->gui_id_base | 0x42, text_get(0x23CE), menu->gui_id_base | 0x3F, NULL);
                            init_w60(&w15, 0x45, menu->gui_id_base | 0x45, 0x7571, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
                            init_w40(&w16, 9, menu->gui_id_base | 0x3E, text_get(0xFF0));
                            init_w40(&w17, 4, menu->gui_id_base | 0x3D, text_get(0x2403));
                            init_w110(&w18, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x3C, text_get(0x2400));
                            init_w110(&w19, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x3B, text_get(0x23C5));
                            init_w110(&w20, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x3A, text_get(0x23BF));
                            init_w110(&w21, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x39, text_get(0x23C6));
                            init_w110(&w22, 0xFFFFFFFFU, 0, NULL, menu->gui_id_base | 0x38, text_get(0x23C1));

                            init_desc(&layout);
                            layout.f44 = 0x17;
                            layout.f48[0] = &w0;
                            layout.f48[1] = &w1;
                            layout.f48[2] = &w2;
                            layout.f48[3] = &w3;
                            layout.f48[4] = &type_filter;
                            layout.f48[5] = &map_filter;
                            layout.f48[6] = &w6;
                            layout.f48[7] = &w7;
                            layout.f48[8] = &w8;
                            layout.f48[9] = &w9;
                            layout.f48[10] = &w10;
                            layout.f48[11] = &w11;
                            layout.f48[12] = &w12;
                            layout.f48[13] = &w13;
                            layout.f48[14] = &w14;
                            layout.f48[15] = &w15;
                            layout.f48[16] = &w16;
                            layout.f48[17] = &w17;
                            layout.f48[18] = &w18;
                            layout.f48[19] = &w19;
                            layout.f48[20] = &w20;
                            layout.f48[21] = &w21;
                            layout.f48[22] = &w22;

                            mp_screen_create_widgets(menu, &layout);
                        }
                    }
                }
            }
        }
    }
    menu->filters_ready = 0;
    return menu;
}
