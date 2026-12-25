#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Entry {
    u8 locked;
    u8 x1;
    u8 pad2[0x2];
    s32 id;
} Entry;

typedef struct Page {
    u8 pad0[0x14];
    s32 image;
    s32 frame;
    u8 pad1C[0x23C];
} Page;

typedef struct Level {
    u8 pad0[0x8];
    s32 name;
} Level;

typedef struct Colour {
    s32 x0;
    s32 x4;
    s32 x8;
    u32 xC;
    u8 pad10[0x10];
} Colour;

extern Page D_0030B358[];
extern s32 star_map_page;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 player_bolts[];
s32 challenge_menu_level = 1;
extern char D_0030B268[];
extern char D_0030B280[];
extern char D_0030B208[];
extern char D_0030B238[];
extern char D_0030B298[];
extern char D_0030B2C8[];
extern char D_0030B2F8[];
extern char D_0030B328[];
extern char D_0021F968[];
extern char D_0021F970[];
char D_00221850[8] = "";
char D_00221858[8] = "";
extern u8 D_001CDA28[];
extern u8 D_001CE3E8[];
extern u8 D_001CDCD0[];
extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void text_format_signed_number(char *, s32, s32);
extern s32 func_004BF188(s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_004BF210(s32, s32 *, s32 *);
extern s32 func_004C12F0(s32);
extern void func_00498C98(Colour *);
extern s32 func_0054AAD8(s32);
extern Level *func_0054A980(s32);
extern s32 level_challenge_count(s32);
extern s32 func_004C0F78(s32);
extern s32 func_004C0E80(s32);
extern void func_00499CE0(s32);
extern s32 func_004BF2C0(s32);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);
extern s32 func_004BF110(s32);

static inline s32 slotCount(s32 kind)
{
    return (kind != 15 && kind != 35) ? 15 : 0;
}

/* Fills the information panel for entry `entry`, probably a travel destination. A locked entry (x0
   set) shows two formatted amounts and an optional pair of requirement counts; otherwise it
   shows a level name, counters and an optional done-out-of-needed line. It also loads the
   panel's two images. */
void func_004C04F8(Entry *entry)
{
    s32 context = gui_context_current();
    Page *page = &D_0030B358[context];
    s32 kind = 1;
    Colour c;
    s32 a;
    s32 b;
    s32 n;
    s32 m;
    Level *level;

    if (is_online_game == 0 && D_0021EDD8 == 1) {
        kind = 21;
    }
    if (entry->locked) {
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x18), 1);
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x24), 0);
        text_format_signed_number(D_0030B268, player_bolts[0], 0);
        text_format_signed_number(D_0030B280, func_004BF188(entry->id), 0);
        libc_sprintf(D_0030B208, text_get(0x2EF6), D_0030B268);
        libc_sprintf(D_0030B238, text_get(0x2EF6), D_0030B280);
        gui_element_set_text(ui_id_offset(&star_map_page, 0x1D), D_0030B208);
        gui_element_set_text(ui_id_offset(&star_map_page, 0x21), D_0030B238);
        a = 0;
        b = 0;
        func_004BF210(entry->id, &a, &b);
        if (a > 0) {
            n = func_004C12F0(b);
            libc_sprintf(D_0030B298, D_0021F968, n);
            libc_sprintf(D_0030B2C8, D_0021F968, a);
            gui_element_set_text(ui_id_offset(&star_map_page, 0x1F), D_0030B298);
            gui_element_set_text(ui_id_offset(&star_map_page, 0x23), D_0030B2C8);
            c.x0 = 0;
            c.x4 = b;
            func_00498C98(&c);
            gui_element_set_image_index(ui_id_offset(&star_map_page, 0x1E), c.x8);
            gui_element_set_image_index(ui_id_offset(&star_map_page, 0x22), c.x8);
            gui_element_set_color(ui_id_offset(&star_map_page, 0x1E), c.xC);
            gui_element_set_color(ui_id_offset(&star_map_page, 0x22), c.xC);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x1E), 1);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x1F), 1);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x22), 1);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x23), 1);
        } else {
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x1E), 0);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x1F), 0);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x22), 0);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x23), 0);
        }
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x13), 0);
    } else {
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x18), 0);
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x24), 1);
        level = func_0054A980(func_0054AAD8(kind));
        gui_element_set_text(ui_id_offset(&star_map_page, 0x25), text_get(level->name));
        if (entry->id == 0) {
            libc_sprintf(D_0030B2F8, text_get(0x2EEA), level_challenge_count(kind), slotCount(kind));
            gui_element_set_text(ui_id_offset(&star_map_page, 0x27), D_0030B2F8);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x27), 1);
        } else {
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x27), 0);
        }
        if (entry->x1) {
            gui_element_set_text(ui_id_offset(&star_map_page, 0x28), text_get(0x3480));
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x28), 1);
            n = func_004C0F78(entry->id);
            if (n > 0) {
                m = func_004C0E80(entry->id);
                libc_sprintf(D_00221850, D_0021F970, m);
                libc_sprintf(D_00221858, D_0021F970, n);
                libc_sprintf(D_0030B328, text_get(0x2EF7), D_00221850, D_00221858);
                gui_element_set_text(ui_id_offset(&star_map_page, 0x26), D_0030B328);
                gui_element_set_visible(ui_id_offset(&star_map_page, 0x26), 1);
            } else {
                gui_element_set_visible(ui_id_offset(&star_map_page, 0x26), 0);
            }
        } else {
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x28), 0);
            gui_element_set_visible(ui_id_offset(&star_map_page, 0x26), 0);
        }
        gui_element_set_visible(ui_id_offset(&star_map_page, 0x13), 1);
    }
    if (page->image) {
        func_00499CE0(page->image);
    }
    if (entry->id == 0) {
        page->image = func_00499CA0(D_001CDA28 + entry->id % 20 * 8, -1);
    } else {
        page->image = func_00499CA0(D_001CE3E8 + func_004BF2C0(entry->id) * 8, -1);
    }
    func_00506120(ui_id_offset(&star_map_page, 9), page->image);
    if (page->frame) {
        func_00499CE0(page->frame);
    }
    page->frame = func_00499CA0(D_001CDCD0, -1);
    func_00506120(ui_id_offset(&star_map_page, 0xB), page->frame);
    gui_element_set_text(ui_id_offset(&star_map_page, 0x13), text_get(func_004BF110(entry->id)));
    gui_element_set_visible(ui_id_offset(&star_map_page, 0xD), 0);
    gui_element_set_visible(ui_id_offset(&star_map_page, 0xE), 0);
    gui_element_set_visible(ui_id_offset(&star_map_page, 0xF), 0);
    gui_element_set_visible(ui_id_offset(&star_map_page, 0x16), 0);
    gui_element_set_visible(ui_id_offset(&star_map_page, 0x15), 0);
    gui_element_set_visible(ui_id_offset(&star_map_page, 0x14), 0);
    challenge_menu_level = func_0054AAD8(1);
}
