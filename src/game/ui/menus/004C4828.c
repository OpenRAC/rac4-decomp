/* cflags: */
/* C from the PAL source src/pal/game/ui/menus/004C5650.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Menu {
    u8 pad0[0x1C];
    char x1C[0x10];
    char x2C[0x8];
    char x34[0x4];
    char x38[8][4];
    u8 pad58[0x1C];
} Menu;

typedef struct Profile {
    u8 pad0[0xBD];
    u8 xBD;
} Profile;

typedef struct Item {
    s32 id;
    u8 pad4[0x8];
} Item;

typedef struct Pair {
    s32 id;
    s32 x4;
} Pair;

typedef struct Count {
    s32 n;
} Count;

extern Menu weapon_mod_menus[];
extern s32 D_00221880;
extern s32 D_00221888;
extern Profile D_00171D38;
extern Count *hero_count_ptr;
extern Item D_003D2180[];
extern Pair D_003D21F8[];
extern Pair D_003D2248[];
extern s32 D_003D2320[];
extern Pair D_003D22E0[];
extern Pair D_003D2298[];
extern s32 D_003D2168[];
extern s32 gui_context_current(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void func_00506B70(s32);
extern s32 gui_group_append_element();
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);
extern void gui_group_set_flag(s32, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_size(s32, f32, f32);
extern void func_00430E80(s32);
extern s32 func_004989C0(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern s32 gui_text_box_set_option();
extern void func_005065F8(s32, s32, s32);
extern s32 func_004C2EE0(s32, s32);

/* Creates and arranges the weapon mod screen's widgets: scales chosen from byte 0xBD of
   D_00171D38 (probably the language), labels, one colored marker per entry counted at `hero_count_ptr`
   and the weapon and mod widget tables. */
void func_004C4828(void)
{
    s32 context = gui_context_current();
    f32 one = 1.0f;
    Menu *menu = &weapon_mod_menus[context];
    Profile *profile;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 h;
    s32 g;
    f32 scale;
    f32 rate;

    func_00501638(&D_00221880, 0x1F, -1);
    func_00505B70(0xF, D_00221880);
    func_00506B70(ui_id_offset(&D_00221880, -1));
    g = D_00221880;
    gui_group_append_element(g, ui_id_offset(&D_00221880, -1));
    h = ui_id_offset(&D_00221880, 0x4C);
    gui_element_set_fill_fraction(h, ui_id_offset(&D_00221880, -1), 0, one, 0.0f);
    gui_group_set_flag(ui_id_offset(&D_00221880, -1), 1, 1);
    func_00501638(&D_00221888, 0x20, -1);
    gui_group_append_element(ui_id_offset(&D_00221880, -1), D_00221888);
    gui_element_set_text(ui_id_offset(&D_00221880, 0x3C), text_get(0x3050));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x3D), text_get(0x3051));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x3E), text_get(0x3052));
    profile = &D_00171D38;
    if (profile->xBD == 2) {
        scale = 0.87f;
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3C), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3D), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3E), one, one);
        gui_element_set_size(ui_id_offset(&D_00221888, 0x4F), 0.98f, 0.98f);
    }
    if (profile->xBD == 3) {
        scale = 0.95f;
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3C), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3D), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3E), one, one);
    }
    if (profile->xBD == 4) {
        scale = 0.95f;
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3C), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3D), one, one);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x3E), one, one);
        gui_element_set_size(ui_id_offset(&D_00221888, 0x4F), 0.88f, 0.88f);
    }
    if (profile->xBD == 5) {
        scale = 0.9f;
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221880, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset(&D_00221888, 0x4F), 0.85f, 0.85f);
    }
    for (i = 0; i < hero_count_ptr->n; i++) {
        func_00430E80(ui_id_offset(&D_00221880, i + 0xDC));
        gui_element_set_size(ui_id_offset(&D_00221880, i + 0xDC), 0.04f, 0.0533332f);
        gui_element_set_color(ui_id_offset(&D_00221880, i + 0xDC), func_004989C0(i, 0));
        gui_element_set_image_index(ui_id_offset(&D_00221880, i + 0xDC), 0x7581);
        g = D_00221880;
        gui_group_append_element(g, ui_id_offset(&D_00221880, i + 0xDC));
    }
    rate = 0.00031f;
    gui_element_set_text(ui_id_offset(&D_00221888, 0x4F), text_get(0x3053));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x48), text_get(0x239F));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x4A), text_get(0x239E));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x47), text_get(0x3054));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x42), text_get(0x3055));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x40), text_get(0x239C));
    gui_element_set_text(ui_id_offset(&D_00221880, 0x4B), menu->x1C);
    gui_element_set_text(ui_id_offset(&D_00221880, 0x49), menu->x2C);
    gui_element_set_text(ui_id_offset(&D_00221880, 0x46), menu->x34);
    gui_text_box_set_options(ui_id_offset(&D_00221888, 0x53), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&D_00221888, 0x53), 1);
    func_00506408(ui_id_offset(&D_00221888, 0x53), 0xB4, 10, rate);
    gui_element_set_text(ui_id_offset(&D_00221888, 0x51), text_get(0x304F));
    gui_text_box_set_options(ui_id_offset(&D_00221888, 0x51), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&D_00221888, 0x51), 1);
    func_00506408(ui_id_offset(&D_00221888, 0x51), 0xB4, 10, rate);
    gui_element_set_text(ui_id_offset(&D_00221888, 0x50), text_get(0x304E));
    gui_text_box_set_options(ui_id_offset(&D_00221888, 0x50), 1, 1, 1, 0, 0, 1, 0, 0);
    gui_text_box_set_option(ui_id_offset(&D_00221888, 0x50), 0x400, 1);
    func_005065F8(ui_id_offset(&D_00221888, 0x50), 0, 1);
    gui_element_set_shadow(ui_id_offset(&D_00221888, 0x50), 1);
    func_00506408(ui_id_offset(&D_00221888, 0x50), 0xB4, 20, 0.001f);
    for (i = 0; i < 10; i++) {
        gui_element_set_shadow(ui_id_offset(&D_00221880, D_003D2180[i].id), 1);
        h = ui_id_offset(&D_00221880, D_003D2180[i].id);
        gui_element_set_color(h, func_004C2EE0(i, 0));
    }
    for (j = 9; j >= 0; j--) {
        gui_element_set_shadow(ui_id_offset(&D_00221880, D_003D21F8[9 - j].id), 1);
        gui_element_set_shadow(ui_id_offset(&D_00221888, D_003D2248[9 - j].id), 1);
    }
    for (k = 0; k < 8; k++) {
        gui_element_set_text(ui_id_offset(&D_00221888, D_003D2320[k]), menu->x38[k]);
        gui_element_set_shadow(ui_id_offset(&D_00221888, D_003D22E0[k].id), 1);
        gui_element_set_shadow(ui_id_offset(&D_00221888, D_003D2298[k + 1].id), 1);
    }
    for (l = 5; l >= 0; l--) {
        gui_element_set_shadow(ui_id_offset(&D_00221888, D_003D2168[5 - l]), 1);
    }
}
