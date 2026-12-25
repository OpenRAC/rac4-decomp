#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 text_get(s32);
extern void func_0046A290(s32 arg0);
extern void func_00497980(s32 arg0);
extern void func_00498CF8(void);
extern void func_0049B1A0(s32 arg0, s32 arg1);
extern void func_0049B2F8(s32 arg0, s32 arg1);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern void func_004BDD90(void);
extern s32 func_004BEEA0(s32);
extern s32 gui_context_current(void);
extern void func_004BDD60(s32);
extern s32 current_challenge_index;
extern s32 current_level;
extern u8 level_progress[];
extern s32 D_00241B00[];
extern char D_0030B358[];

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 w4;
    s32 w8;
} Type1;

typedef struct {
    s32 unk0;
    s32 unk4;
    Type1 *p;
    s32 pad[3];
} Type2;

s32 D_0021F934 = 0;
u8 D_0021F938 = 0;
u8 D_0021F939 = 0;
u8 D_0021F93A = 0;

/* Handles confirm on the selected destination: rejects locked entries, shows a message box when
   travel is not allowed, or records the choice and starts the trip or the cup. */
void func_004BDA08(void) {
    s32 player;
    char *menu;
    char *list;
    Type2 *entry;
    s32 idx;
    Type1 *item;
    s32 saved;
    s32 mode;
    s32 state;
    s32 count;
    s32 n;
    s32 a;
    s32 b;
    s32 r;
    void **obj;
    void (*fn)(void);

    player = gui_context_current();
    menu = D_0030B358 + player * 600;
    list = menu + 0x1EC;
    if (*(s32 *)(list + 0x50) <= 0) {
        return;
    }
    idx = *(s32 *)(list + 0x54);
    if (idx < 0) {
        entry = 0;
    } else {
        entry = (Type2 *)(*(s32 *)(list + 0x34) + idx * 0x18);
    }
    item = entry->p;
    saved = *(s32 *)(menu + 0x240);
    if (item->b0 != 0) {
        func_00497980(4);
        return;
    }
    n = 20;
    a = level_progress[0x69];
    if (a > 0) {
        b = level_progress[0x1C5];
    }
    if (a <= 0 || b <= 0) {
        func_00498CF8();
        D_0021F93A = 0;
        D_0021F939 = 0;
        D_0021F938 = 0;
        func_0049B2F8(player, -1);
        return;
    }
    count = 1;
    mode = current_level % n;
    state = current_challenge_index;
    if (item->w8 == 0) {
        count = item->w4;
    }
    func_00497980(7);
    if ((mode == 1 && !((state < 9 && D_00241B00[0] == 0) || item->w8 != 1 || item->w4 != 0))
        || (mode != 1 && item->w8 == 1)) {
        func_0049E790(4, (const char *)text_get(0x362E), func_004BDD60, 3, 0, 0, 0, -1.0f);
        return;
    }
    if (item->b2 == 0 || (mode == 1 && item->w8 == 1 && item->w4 != 0) || mode == count % 20) {
        D_0021F934 = saved;
        D_0021F938 = 1;
        D_0021F939 = 1;
        if (item->w8 == 1) {
            r = func_004BEEA0(count);
            if (mode == 1 && (current_challenge_index < 8 || D_00241B00[0] != 0)) {
                func_0049B1A0(player, 14);
                return;
            }
            obj = class_vtable_get(0x20A3, 0x10, 0x1C);
            if (obj != 0) {
                fn = (void (*)(void))obj[6];
                if (fn != 0) {
                    fn();
                }
            }
            func_0046A290(r);
            func_004BDD90();
        } else {
            func_0049B1A0(player, 2);
        }
    } else if (item->w8 == 1) {
        func_0049E790(player, (const char *)text_get(0x362E), func_004BDD60, 3, 0, 0, 0, -1.0f);
    } else {
        func_0049E790(player, (const char *)text_get(0x3056), func_004BDD60, 3, 0, 0, 0, -1.0f);
    }
}
