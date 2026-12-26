#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[4];
    void (*set_label)(VObj *, void *);
    u8 pad2C[0x48 - 0x2C];
    void (*set_scale)(VObj *, f32, f32);
    u8 pad4C[0x64 - 0x4C];
    void (*set_color)(VObj *, u32);
    u8 pad68[0xE8 - 0x68];
    void (*set_text)(VObj *, void *);
} WidgetVtbl;
struct VObj {
    u8 pad0[0x58];
    WidgetVtbl *vtable;
};
typedef struct {
    VObj *v[26];
} Rows;
typedef struct {
    u8 pad0[0xB0];
    VObj *items[26];
    u8 pad118[0x240 - 0x118];
    s32 element_id_base;
    u8 pad244[0x284 - 0x244];
    s32 game_index;
} GameInfoScreen;

typedef struct { char c[2]; } Str2;
typedef struct { void *s[2]; } L2;
typedef struct { void *s[3]; } L3;
typedef struct { void *s[4]; } L4;
typedef struct { s32 v[4]; } I4;
typedef struct { s32 v[8]; } I8;

extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void text_from_utf8_n_mp(void *, void *, s32);
extern s32 mp_game_setting_index_pal(s32);
extern s32 text_get(s32 arg0);
extern s32 gui_element_set_position_mp_menu(s32 handle, f32 a, f32 b);
extern int *mp_game_settings_construct(int *arg0);
extern void mp_game_settings_destructor(int *arg0, int arg1);
extern s32 mp_game_setting_value_get_pal(s32 *a0, s32 a1);
extern void mp_game_settings_load_from_game_info(s32 object, s32 source);
extern void mp_screen_start_widgets(void *menu);
extern void mp_screen_push_layer_pal(u8 *arg0);
extern s32 mp_map_name_for_level(s32);
extern const char *mp_game_type_name(s32 index);
extern u8 *mp_game_get_info(u8 *arg0, s32 arg1);

extern char mp_game_info_empty_label[];
extern s8 mp_game_info_number_format[];
extern I4 D_L00_00221748[];
extern s32 mp_session_pal;
extern Str2 mp_game_info_empty_title[];
extern I8 mp_game_info_weapon_setting_ids[];
extern struct { u8 pad[0xBD]; u8 language; } game_settings;

#define SET_TEXT(item, text)      \
    {                             \
        VObj *p = item;           \
        p->vtable->set_text(p, text);     \
    }

#define STR(id) ((void *)func_0045E850(id))
static inline s32 get_value(s32 *ws, s32 id) {
    return mp_game_setting_value_get_pal(ws, mp_game_setting_index_pal(id));
}
#define GET(id) get_value((s32 *)ws, id)
#define NUM_ROW(value, label)                                     \
    {                                                             \
        char num[0x50];                                           \
        func_0011A518(num, 0, 0xA);                               \
        func_0011D920((s8 *)num, D_L00_00221740, value);              \
        func_L00_005C2988(num, num, func_0011AB04((u8 *)num));        \
        rows->v[row]->vtable->set_label(rows->v[row], STR(label));         \
        rows->v[row]->vtable->set_text(rows->v[row], num);                \
        row++;                                                    \
    }

/* Fills the game info page from the selected game's settings: title, map, mode, time limit and
   the mode's rule rows, then lights or dims twelve icons by their settings. */
void mp_game_info_menu_refresh(GameInfoScreen *page) {
    s32 i;
    s32 row;
    u8 *game;
    Rows *rows = (Rows *)page->items;

    mp_screen_push_layer_pal((u8 *)page);
    mp_screen_start_widgets(page);
    gui_element_set_position_mp_menu(page->element_id_base, 0.0f, 0.0f);
    for (i = 2; i < 13; i++) {
        page->items[i]->vtable->set_label(page->items[i], mp_game_info_empty_label);
        page->items[i]->vtable->set_text(page->items[i], mp_game_info_empty_label);
    }
    game = mp_game_get_info(*(u8 **)(mp_session_pal + 0x48), page->game_index);
    page->items[13]->vtable->set_state(page->items[13], 1, 0);
    if (game != NULL) {
        /* The extra braces give the title buffer's stack slot back to the blocks below. */
        { {
            char title[0x50];
            *(Str2 *)title = mp_game_info_empty_title[0];
            libc_memset(title + 2, 0, 0x4E);
            row = 4;
            text_from_utf8_n_mp(title, game + 0x134, libc_strlen(game + 0x134));
            page->items[0]->vtable->set_text(page->items[0], title);
        } }
        {
            u8 ws[0x470];
            s32 mode;
            s32 v3;

            mp_game_settings_construct((int *)ws);
            mp_game_settings_load_from_game_info((s32)ws, (s32)game);
            mode = GET(5);
            v3 = GET(3);
            page->items[2]->vtable->set_label(page->items[2], STR(0xFE9));
            SET_TEXT(page->items[2], (void *)mp_map_name_for_level(v3));
            page->items[3]->vtable->set_label(page->items[3], STR(0xFEA));
            SET_TEXT(page->items[3], (void *)mp_game_type_name(mode));
            if (mode != 0) {
                s32 n = GET(0x43) * 5;
                page->items[4]->vtable->set_label(page->items[4], STR(0x3516));
                if (n == 0) {
                    SET_TEXT(page->items[4], STR(0x1328));
                    row++;
                } else {
                    char num[0x50];
                    libc_memset(num, 0, 0xA);
                    libc_sprintf((s8 *)num, mp_game_info_number_format, n);
                    text_from_utf8_n_mp(num, num, libc_strlen((u8 *)num));
                    rows->v[row]->vtable->set_text(rows->v[row], num);
                    row++;
                }
            }
            if (row < 13) {
                rows->v[row]->vtable->set_label(rows->v[row], STR(0x2EC5));
                if (GET(0x3B) != 0) {
                    if (GET(0x3C) != 0) {
                        SET_TEXT(rows->v[row++], STR(0x311A));
                    } else {
                        SET_TEXT(rows->v[row++], STR(0xF3E));
                    }
                } else {
                    SET_TEXT(rows->v[row++], STR(0xF3F));
                }
            }
            if (row < 13) {
                L3 labels;
                s32 sel;
                s32 v;
                labels = (L3){{STR(0xF2C), STR(0x3487), STR(0x3488)}};
                v = GET(0x33);
                sel = GET(0x20) != 0 ? v : 2;
                rows->v[row]->vtable->set_label(rows->v[row], STR(0x3486));
                rows->v[row]->vtable->set_text(rows->v[row], labels.s[sel]);
                row++;
            }
            if (mode == 4 || mode == 2) {
                if (row < 13) {
                    L2 labels;
                    s32 v;
                    labels = (L2){{STR(0xF3F), STR(0xF3E)}};
                    v = GET(0x35);
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x341F));
                    rows->v[row]->vtable->set_text(rows->v[row], labels.s[v]);
                    row++;
                }
            }
            if (row < 13) {
                L2 labels;
                s32 v;
                labels = (L2){{STR(0xF3F), STR(0xF3E)}};
                v = GET(0x34);
                rows->v[row]->vtable->set_label(rows->v[row], STR(0x3420));
                rows->v[row]->vtable->set_text(rows->v[row], labels.s[v]);
                row++;
            }
            if (mode == 0) {
                s32 state = 0;
                if (GET(0x31) != 0) {
                    state = GET(0x37) != 0 ? 1 : 2;
                }
                if (state != 1 && state != 2) {
                    if (row < 13) {
                        if (GET(0x37) == 0) {
                            NUM_ROW(GET(8), 0x2EE2);
                        }
                    }
                }
                if (state != 2) {
                    if (row < 13) {
                        NUM_ROW(GET(9), 0x2EA4);
                    }
                }
                if (row < 13) {
                    NUM_ROW(GET(0xA), 0x2EA5);
                }
                if (row < 13) {
                    L2 labels;
                    labels = (L2){{STR(0x311B), STR(0x311C)}};
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x311D));
                    SET_TEXT(rows->v[row++], labels.s[GET(0x3D) != 0 ? 0 : 1]);
                }
                if (row < 13) {
                    L3 labels;
                    labels = (L3){{STR(0x1328), STR(0x311E), STR(0x311F)}};
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x3120));
                    rows->v[row]->vtable->set_text(rows->v[row], labels.s[state]);
                    row++;
                }
            } else if (mode == 3) {
                if (row < 13) {
                    NUM_ROW(GET(8), 0x2EC9);
                }
                if (row < 13) {
                    NUM_ROW(GET(9), 0x2ECA);
                }
                if (row < 13) {
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x3122));
                    SET_TEXT(rows->v[row++], GET(0x39) != 0 ? STR(0xF3E) : STR(0xF3F));
                }
                if (row < 13) {
                    NUM_ROW(GET(0xA), 0x3123);
                }
            } else if (mode == 4) {
                if (row < 13) {
                    NUM_ROW(GET(8), 0x2EC4);
                }
                if (row < 13) {
                    L3 labels;
                    labels = (L3){{STR(0x3487), STR(0x3517), STR(0x3518)}};
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x2ECB));
                    SET_TEXT(rows->v[row++], labels.s[GET(0x3F)]);
                }
                {
                    L4 labels;
                    labels = (L4){{STR(0xF3F), STR(0x3513), STR(0xF2C), STR(0x3514)}};
                    if (game_settings.language == 0) {
                        rows->v[row]->vtable->set_scale(rows->v[row], 0.9f, 0.9f);
                    }
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x3519));
                    SET_TEXT(rows->v[row], labels.s[GET(9) / 2]);
                }
            } else if (mode == 1) {
                if (row < 13) {
                    NUM_ROW(GET(8), 0x2EC1);
                }
                if (row < 13) {
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x2EC2));
                    SET_TEXT(rows->v[row++], GET(9) != 0 ? STR(0xF3F) : STR(0xF3E));
                }
                if (row < 13) {
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x2EC3));
                    SET_TEXT(rows->v[row++], GET(0xA) != 0 ? STR(0xF3E) : STR(0xF3F));
                }
                if (row < 13) {
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x3121));
                    SET_TEXT(rows->v[row++], GET(0x3E) != 0 ? STR(0xF3E) : STR(0xF3F));
                }
            } else if (mode == 2) {
                if (row < 13) {
                    NUM_ROW(GET(8), 0x2EC4);
                }
                if (row < 13) {
                    L2 labels;
                    s32 v;
                    labels = (L2){{STR(0xF3F), STR(0xF3E)}};
                    v = GET(0x32);
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x3512));
                    rows->v[row]->vtable->set_text(rows->v[row], labels.s[v]);
                    row++;
                }
                if (row < 13) {
                    rows->v[row]->vtable->set_label(rows->v[row], STR(0x2EC6));
                    SET_TEXT(rows->v[row++], GET(0x36) != 0 ? STR(0xF3E) : STR(0xF3F));
                }
            }
            {
                I8 ids;
                I4 ids2;
                s32 j;
                s32 k;
                ids = mp_game_info_weapon_setting_ids[0];
                for (j = 0; j < 8; j++) {
                    if (GET(ids.v[j]) != 0) {
                        rows->v[14 + j]->vtable->set_color(rows->v[14 + j], 0x70B6AB9E);
                    } else {
                        rows->v[14 + j]->vtable->set_color(rows->v[14 + j], 0x80404040);
                    }
                }
                ids2 = D_L00_00221748[0];
                for (k = 0; k < 4; k++) {
                    if (GET(ids2.v[k]) != 0) {
                        rows->v[22 + k]->vtable->set_color(rows->v[22 + k], 0x70B6AB9E);
                    } else {
                        rows->v[22 + k]->vtable->set_color(rows->v[22 + k], 0x80404040);
                    }
                }
            }
            mp_game_settings_destructor((int *)ws, 2);
        }
    }
    if (game_settings.language == 3 || game_settings.language == 5) {
        s32 j;

        for (j = 2; j < 12; j++) {
            rows->v[j]->vtable->set_scale(rows->v[j], 0.8f, 0.8f);
        }
    }
}
