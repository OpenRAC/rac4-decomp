#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[0x48];
    s32 f64;
    s32 f68;
    s32 f6C;
    u8 pad70[4];
} Player004C1640; /* 0x74 */

typedef struct {
    u8 pad0[0x26E4];
    void* f26E4;
} State004C1640;

typedef struct {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0xBE4];
    void** f2F00;
} Obj004C1640;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Slot004C1640; /* 0xC */

typedef struct {
    s32 f0;
    s32 f4;
} Pair004C1640;

extern Player004C1640 weapon_mod_menus[];
extern void* D_00221880;
extern void* D_00221888;
extern u8 D_001CDAB8[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Obj004C1640* D_0021EDB8;
extern Obj004C1640* hero_list[10];
extern s32* hero_count_ptr;
extern Slot004C1640 D_003D2180[10];
extern Pair004C1640 D_003D2298[10];
extern Pair004C1640 D_003D22E0[8];
extern s32 D_003D2320[8];

u8 D_0021F978 = 1;
f32 D_0021F97C = 0;
f32 D_0021F980 = 0;
f32 D_0021F984 = 0;
f32 D_0021F988 = 0;
f32 D_0021F98C = 0;
f32 D_0021F990 = 0;

s32 gui_context_current(void);
State004C1640* local_hero_get(s32);
void func_004C4828(void);
void* ui_id_offset(void*, s32);
void gui_element_set_image_index(void*, s32);
s32 func_00499CA0(void*, s32);
s32 func_00506120(void*, s32);
void gui_element_set_visible(void*, s32);
s32 func_004978C0(s32);
s32 func_00548DA0(void*, s32);
s32 func_00498120(s32);
void gui_element_get_rect(void*, f32*, f32*, s32*, s32*);
void gui_element_set_position(void*, f32, f32);
void* weapon_def_get(s32, s32);
s32 func_0054A7E0(void*, s32);
s32 func_004989F0(s32);
void gui_element_set_color(void*, s32);
void func_004C2610(void);
s32 omega_mod_is_owned(void*, s32);
void* func_00549B00(s32);
void gui_element_get_size(void*, f32*, f32*);
s32 alpha_mod_total_count(void*, s32);
void* func_00549AE8(s32);
void weapon_mod_menu_unhighlight_tab(void);
void func_0049D170(s32, s32, void*);
void func_0049D280(s32, s32);
void func_0049C400();
void weapon_mod_menu_highlight_weapon(void);
void weapon_mod_menu_highlight_tab(void);
void func_0049C290(s32, s32);
void gui_element_set_size(void *, f32, f32);

/* Builds the weapon mod screen for the current context: loads its images, lays out the ten
   weapon slots and the two sets of eight mods, and preselects the weapon the hero holds. */
void func_004C1640(void) {
    f32 x;
    f32 y;
    s32 sp8;
    s32 context;
    s32 held_weapon;
    Player004C1640* menu;
    State004C1640* hero;
    s32 i;
    s32 m;
    s32 a;
    s32 j;
    s32 k;
    void *w;
    s32 s3;
    s32 s4;
    s32 s1;

    context = gui_context_current();
    held_weapon = -1;
    menu = &weapon_mod_menus[context];
    hero = local_hero_get(context);

    menu->f0 = 0;
    menu->f10 = 0;
    menu->f14 = 0;
    menu->f18 = 0;
    menu->fC = 0;
    menu->f64 = 0;
    func_004C4828();
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x1D), 1);

    menu->f68 = func_00499CA0(D_001CDAB8 + 8, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x22), 1);
    func_00506120(ui_id_offset(&D_00221880, 0x22), menu->f68);

    menu->f6C = func_00499CA0(D_001CDAB8, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x21), 1);
    func_00506120(ui_id_offset(&D_00221880, 0x21), menu->f6C);

    if (is_online_game == 0) {
        if (D_0021EDD8 == 0) {
            held_weapon = D_0021EDB8->f2318;
        } else if (D_0021EDD8 == 1) {
            {
                Obj004C1640** p = hero_list;
                Obj004C1640* obj = *p;
                for (j = 0; j < 10; j++) {
                    if (obj != NULL && ((s32)obj->f2F00[0x1A0 / 4] & 0x40)) {
                        held_weapon = obj->f2318;
                    }
                    obj = *++p;
                }
            }
        }
    }

    for (a = 0; a < *hero_count_ptr; a++) {
        gui_element_set_visible(ui_id_offset(&D_00221880, a + 0xDC), 0);
    }

    menu->fC = -1;
    for (s3 = 0; s3 < 10; s3++) {
        s4 = func_004978C0(s3);
        gui_element_set_visible(ui_id_offset(&D_00221880, D_003D2180[s3].f8), 0);
        if (func_00548DA0(hero->f26E4, s4) != 0) {
            if (menu->fC < 0) {
                menu->fC = s3;
            }
            if (s4 == held_weapon && s4 >= 0) {
                menu->fC = s3;
            }
            for (s1 = 0; s1 < *hero_count_ptr; s1++) {
                if (s4 == func_00498120(s1)) {
                    gui_element_get_rect(ui_id_offset(&D_00221880, D_003D2180[s3].f0), &x, &y, &sp8, &sp8);
                    gui_element_set_position(ui_id_offset(&D_00221880, s1 + 0xDC), x, y);
                    gui_element_set_visible(ui_id_offset(&D_00221880, s1 + 0xDC), 1);
                }
            }
            gui_element_set_visible(ui_id_offset(&D_00221880, D_003D2180[s3].f0), 1);
            gui_element_set_image_index(ui_id_offset(&D_00221880, D_003D2180[s3].f0), *(u16*)((u8*)weapon_def_get(s4, 0) + 0x36));
            gui_element_set_image_index(ui_id_offset(&D_00221880, D_003D2180[s3].f8), 0x7581);
            {
                s32 ret = func_0054A7E0(hero->f26E4, s4);
                if (ret != 0) {
                    gui_element_set_visible(ui_id_offset(&D_00221880, D_003D2180[s3].f8), 1);
                    gui_element_set_color(ui_id_offset(&D_00221880, D_003D2180[s3].f8), func_004989F0(ret));
                }
            }
        } else {
            gui_element_set_visible(ui_id_offset(&D_00221880, D_003D2180[s3].f0), 0);
        }
    }

    func_004C2610();
    for (i = 1; i < 9; i++) {
        if (omega_mod_is_owned(hero->f26E4, i) != 0) {
            gui_element_set_image_index(ui_id_offset(&D_00221888, D_003D2298[i].f0), *(u16*)((u8*)func_00549B00(i) + 0x14));
        } else {
            gui_element_set_image_index(ui_id_offset(&D_00221888, D_003D2298[i].f0), 0x754B);
            gui_element_set_color(ui_id_offset(&D_00221888, D_003D2298[i].f0), 0x80404040);
        }
    }

    if (D_0021F978 != 0) {
        D_0021F978 = 0;
        gui_element_get_size(ui_id_offset(&D_00221888, D_003D22E0[0].f0), &D_0021F97C, &D_0021F980);
        gui_element_get_size(ui_id_offset(&D_00221888, D_003D2320[0]), &D_0021F98C, &D_0021F990);
        D_0021F98C *= 0.75f;
        D_0021F990 *= 0.75f;
        D_0021F984 = D_0021F97C * 0.75f;
        D_0021F988 = D_0021F980 * 0.75f;
    }

    for (m = 0; m < 8; m++) {
        gui_element_set_size(ui_id_offset(&D_00221888, D_003D2320[m]), D_0021F98C, D_0021F990);
        if (alpha_mod_total_count(hero->f26E4, m + 1) != 0) {
            gui_element_set_size(ui_id_offset(&D_00221888, D_003D22E0[m].f0), D_0021F984, D_0021F988);
            gui_element_set_visible(ui_id_offset(&D_00221888, D_003D2320[m]), 1);
            gui_element_set_image_index(ui_id_offset(&D_00221888, D_003D22E0[m].f0), *(u16*)((u8*)func_00549AE8(m + 1) + 0x1C));
        } else {
            gui_element_set_size(ui_id_offset(&D_00221888, D_003D22E0[m].f0), D_0021F97C, D_0021F980);
            gui_element_set_visible(ui_id_offset(&D_00221888, D_003D2320[m]), 0);
            gui_element_set_color(ui_id_offset(&D_00221888, D_003D22E0[m].f0), 0x80404040);
            gui_element_set_image_index(ui_id_offset(&D_00221888, D_003D22E0[m].f0), 0x754B);
        }
    }

    for (a = 0; a < 3; a++) {
        menu->f10 = a;
        weapon_mod_menu_unhighlight_tab();
    }
    menu->f10 = 0;

    func_0049D170(context, 0, ui_id_offset(&D_00221880, 0x23));
    func_0049D280(context, 1);
    w = D_00221880;
    func_0049C400(context, 0, w, ui_id_offset(&D_00221880, 0x23), 0);
    w = D_00221880;
    func_0049C400(context, 1, w, ui_id_offset(&D_00221880, 0x23), 0);
    func_0049C400(context, 2, ui_id_offset(&D_00221888, 0x29), ui_id_offset(&D_00221888, 0x2B), 0);
    func_0049C400(context, 3, ui_id_offset(&D_00221888, 0x29), ui_id_offset(&D_00221888, 0x2B), 0);
    weapon_mod_menu_highlight_weapon();
    weapon_mod_menu_highlight_tab();
    func_0049C290(context, 2);
    menu->f8 = 0xFF;
}
