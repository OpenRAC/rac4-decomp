#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Entry {
    u8 x0;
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

typedef struct Info {
    u8 pad0[0x8];
    s32 x8;
    s32 xC;
    u8 pad10[0x10];
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
} Info;

typedef struct Totals {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x26];
    s16 x36;
} Totals;

typedef struct Colour {
    s32 x0;
    s32 x4;
    s32 x8;
    u32 xC;
    u8 pad10[0x4];
    s32 x14;
    u8 pad18[0x8];
} Colour;

extern Page D_0030B358[];
extern s32 star_map_page;
extern Totals D_00171BC0;
s32 challenge_menu_level = 1;
extern char D_0030B118[];
extern char D_0030B130[];
extern char D_0030B0B8[];
extern char D_0030B0E8[];
extern char D_0030B148[];
extern char D_0030B178[];
extern char D_0030B1A8[];
extern char D_0030B1D8[];
extern char D_0021FA08[];
extern char D_0021FA10[];
char D_00221940[8] = "";
char D_00221948[8] = "";
extern u8 D_001CDAA8[];
extern s32 func_00506BB8(void);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_00506000(s32, s32);
extern s32 func_005062D0(s32, char *);
extern s32 func_00506590(s32, s32);
extern s32 func_005063C0(s32, u32);
extern void text_format_signed_number(char *, s32, s32);
extern char *func_0045E850(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_004C2118(s32);
extern void func_004999D0(Colour *);
extern s32 func_0054C040(s32);
extern Info *func_0054BEE8(s32);
extern s32 level_challenge_count(s32);
extern s32 func_004C1BF8(s32);
extern s32 func_004C1AF8(s32);
extern void func_0049AA18(s32);
extern s32 func_0049A9D8(void *, s32);
extern s32 func_005071B8(s32, s32);

static inline s32 slotCount(s32 kind)
{
    return (kind != 15 && kind != 35) ? 15 : 0;
}

// Fills an info panel for entry item (sibling of func_004C1320): when item->x0
// is set, two formatted numbers and up to two coloured counts; otherwise a
// name, a slot count and an optional extra line. Then two images, and
// func_0054C040(item->id) is stored in `challenge_menu_level`.
void func_004C0A58(Entry *item)
{
    s32 player = func_00506BB8();
    Page *menu = &D_0030B358[player];
    Info *level_info = func_0054BEE8(func_0054C040(item->id));
    Totals *totals;
    s32 cost;
    s32 total;
    s32 k;
    Colour c;
    Colour c2;

    if (item->x0) {
        func_00506000(func_004A2798(&star_map_page, 0x18), 1);
        func_00506000(func_004A2798(&star_map_page, 0x24), 0);
        totals = &D_00171BC0;
        text_format_signed_number(D_0030B118, totals->xC, 0);
        text_format_signed_number(D_0030B130, level_info->x20, 0);
        libc_sprintf(D_0030B0B8, func_0045E850(0x2EF6), D_0030B118);
        libc_sprintf(D_0030B0E8, func_0045E850(0x2EF6), D_0030B130);
        func_005062D0(func_004A2798(&star_map_page, 0x1D), D_0030B0B8);
        func_005062D0(func_004A2798(&star_map_page, 0x21), D_0030B0E8);
        cost = level_info->x28;
        if (cost > 0) {
            k = func_004C2118(level_info->x24);
            libc_sprintf(D_0030B148, D_0021FA08, k);
            libc_sprintf(D_0030B178, D_0021FA08, cost);
            func_005062D0(func_004A2798(&star_map_page, 0x1F), D_0030B148);
            func_005062D0(func_004A2798(&star_map_page, 0x23), D_0030B178);
            c.x0 = 0;
            c.x4 = level_info->x24;
            func_004999D0(&c);
            func_00506590(func_004A2798(&star_map_page, 0x1E), c.x8);
            func_00506590(func_004A2798(&star_map_page, 0x22), c.x8);
            func_005063C0(func_004A2798(&star_map_page, 0x1E), c.xC);
            func_005063C0(func_004A2798(&star_map_page, 0x22), c.xC);
            func_00506000(func_004A2798(&star_map_page, 0x1E), 1);
            func_00506000(func_004A2798(&star_map_page, 0x1F), 1);
            func_00506000(func_004A2798(&star_map_page, 0x22), 1);
            func_00506000(func_004A2798(&star_map_page, 0x23), 1);
        } else if (level_info->x2C) {
            c.x0 = 5;
            c2.x0 = 5;
            c.x4 = level_info->x2C;
            c2.x4 = totals->x36;
            func_004999D0(&c);
            func_004999D0(&c2);
            func_005062D0(func_004A2798(&star_map_page, 0x23), func_0045E850(c.x14));
            func_005062D0(func_004A2798(&star_map_page, 0x1F), func_0045E850(c2.x14));
            func_00506590(func_004A2798(&star_map_page, 0x22), c.x8);
            func_00506590(func_004A2798(&star_map_page, 0x1E), c2.x8);
            func_005063C0(func_004A2798(&star_map_page, 0x22), c.xC);
            func_005063C0(func_004A2798(&star_map_page, 0x1E), c2.xC);
            func_00506000(func_004A2798(&star_map_page, 0x22), 1);
            func_00506000(func_004A2798(&star_map_page, 0x1E), 1);
            func_00506000(func_004A2798(&star_map_page, 0x23), 1);
            func_00506000(func_004A2798(&star_map_page, 0x1F), 1);
        } else {
            func_00506000(func_004A2798(&star_map_page, 0x1E), 0);
            func_00506000(func_004A2798(&star_map_page, 0x1F), 0);
            func_00506000(func_004A2798(&star_map_page, 0x22), 0);
            func_00506000(func_004A2798(&star_map_page, 0x23), 0);
        }
        func_00506000(func_004A2798(&star_map_page, 0x13), 0);
    } else {
        func_00506000(func_004A2798(&star_map_page, 0x18), 0);
        func_00506000(func_004A2798(&star_map_page, 0x24), 1);
        func_005062D0(func_004A2798(&star_map_page, 0x25), func_0045E850(level_info->x8));
        libc_sprintf(D_0030B1A8, func_0045E850(0x2EEA), level_challenge_count(item->id), slotCount(item->id));
        func_005062D0(func_004A2798(&star_map_page, 0x27), D_0030B1A8);
        func_00506000(func_004A2798(&star_map_page, 0x27), 1);
        if (item->x1) {
            func_005062D0(func_004A2798(&star_map_page, 0x28), func_0045E850(0x2EF8));
            func_00506000(func_004A2798(&star_map_page, 0x28), 1);
            total = func_004C1BF8(item->id);
            if (total > 0) {
                k = func_004C1AF8(item->id);
                libc_sprintf(D_00221940, D_0021FA10, k);
                libc_sprintf(D_00221948, D_0021FA10, total);
                libc_sprintf(D_0030B1D8, func_0045E850(0x2EF7), D_00221940, D_00221948);
                func_005062D0(func_004A2798(&star_map_page, 0x26), D_0030B1D8);
                func_00506000(func_004A2798(&star_map_page, 0x26), 1);
            } else {
                func_00506000(func_004A2798(&star_map_page, 0x26), 0);
            }
        } else {
            func_00506000(func_004A2798(&star_map_page, 0x28), 0);
            func_00506000(func_004A2798(&star_map_page, 0x26), 0);
        }
        func_00506000(func_004A2798(&star_map_page, 0x13), 1);
    }
    if (menu->image) {
        func_0049AA18(menu->image);
    }
    menu->image = func_0049A9D8(D_001CDAA8 + (item->id - 1) % 20 * 8, -1);
    func_005071B8(func_004A2798(&star_map_page, 9), menu->image);
    if (menu->frame) {
        func_0049AA18(menu->frame);
    }
    menu->frame = func_0049A9D8(D_001CDAA8 + 0x2A8 + (item->id - 1) % 20 * 8, -1);
    func_005071B8(func_004A2798(&star_map_page, 0xB), menu->frame);
    func_005062D0(func_004A2798(&star_map_page, 0x13), func_0045E850(level_info->xC));
    func_00506000(func_004A2798(&star_map_page, 0xD), 0);
    func_00506000(func_004A2798(&star_map_page, 0xE), 0);
    func_00506000(func_004A2798(&star_map_page, 0xF), 0);
    func_00506000(func_004A2798(&star_map_page, 0x16), 0);
    func_00506000(func_004A2798(&star_map_page, 0x15), 0);
    func_00506000(func_004A2798(&star_map_page, 0x14), 0);
    challenge_menu_level = func_0054C040(item->id);
}
