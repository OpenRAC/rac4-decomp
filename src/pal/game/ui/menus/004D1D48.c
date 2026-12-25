/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* A line of the shop's list: what is for sale, what it costs and what can be chosen. */
typedef struct Item {
    s32 index;
    u8 locked;
    u8 pad5[3];
    s32 count;
    s32 name;
    s32 hint;
    s32 price;
    s32 pad18;
    s32 choices[21];
    struct Row *row;
    char text[4];
} Item;

typedef struct Row {
    s32 item;
    s32 handle;
    u8 pad8[0x18 - 8];
} Row;

typedef struct {
    u8 pad0[0x2C];
    s32 handle;
    u8 pad30[0x6C - 0x30];
} List;

typedef struct {
    s32 phase;
    u8 pad4[4];
    u32 flags;
    u8 padC[0x18 - 0xC];
    Row rows[12];
    List list;
} State;

typedef void (*Renderer)(List *, Row *, s32);

extern State D_0031A960[];
extern s32 D_00221AA0;
extern char D_0031A930[];
extern char D_0021FB98[];
extern char D_0021FBA0[];
extern Item D_003D9630[];
extern u8 cheat_values[8];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *func_0045E850(s32);
extern s32 func_004984A0(s32);
extern u32 func_00499650(s32, s32);
extern void func_004A1920(List *, s32);
extern void func_004A1928(List *, s32, s32);
extern void func_004A1E78(List *, Row *, s32, Renderer, s32, s32);
extern void func_004A2178(List *, Item *, s32);
extern s32 func_004A2798(s32 *, s32);
extern void func_004D18A0(List *, Row *, s32);
extern s32 challenge_completed_count(void);
extern s32 func_004FE208(void);
extern void func_005026A8(s32 *, s32, s32);
extern s32 func_005027A0(s32 *, s32, f32);
extern s32 func_00506000(s32, s64);
extern s32 func_005062D0(s32, const char *);
extern void func_005063C0(s32, u32);
extern s32 func_00506760(s32, s32, s32, s32, s32);
extern s32 func_00506BB8(void);
extern s32 func_00506C08(s32, s32);
extern s32 func_00506E68(s32, s32);

/* Sets up the list of twelve lines and puts it on the screen. */
static __inline__ void open_list(List *list, Row *rows) {
    func_004A1E78(list, rows, 12, func_004D18A0, 0x1C, 1);
    func_00506E68(D_00221AA0, list->handle);
    func_004A1928(list, func_004A2798(&D_00221AA0, 5), 1);
    func_004A1920(list, 1);
}

/* Opens the menu: loads its screen, sets the fixed texts and fills the twelve lines with name, choice and price. */
/* Whether part 4 of the row for item 2 is on. The 64-bit result gives the disc's copy of the comparison, as in src/game/save/004CA8E8.c. */
/* Whether part 4 of the line for item 2 is on. The 64-bit result makes the copy of the comparison, as in src/game/save/004CA8E8.c. */
static __inline__ s64 extra_on(s32 on) {
    s64 r = 0;
    if (!on && is_online_game == 0) {
        s32 one = D_0021EE58 == 1;

        r = one;
    }
    return r;
}

void func_004D1D48(void)
{
    s32 player = func_00506BB8();
    State *state = &D_0031A960[player];
    s32 i;

    func_005026A8(&D_00221AA0, 0x1B, -1);
    func_00506C08(0xF, D_00221AA0);
    func_005027A0(&D_00221AA0, -1, func_004984A0(player));
    libc_sprintf(D_0031A930, D_0021FB98, func_0045E850(0x234F), func_0045E850(0x2350));
    func_005062D0(func_004A2798(&D_00221AA0, 0xD), D_0031A930);
    func_005062D0(func_004A2798(&D_00221AA0, 0xE), func_0045E850(0x2355));
    func_005062D0(func_004A2798(&D_00221AA0, 0xC), func_0045E850(0x2357));
    func_005062D0(func_004A2798(&D_00221AA0, 0xB), func_0045E850(0x2356));
    if (!D_003D9630[0].locked) {
        func_005062D0(func_004A2798(&D_00221AA0, 0xF), func_0045E850(D_003D9630[0].hint));
    } else {
        func_005062D0(func_004A2798(&D_00221AA0, 0xF), func_0045E850(0x16F));
    }
    open_list(&state->list, state->rows);
    for (i = 0; i < 12; i++) {
        Item *item = &D_003D9630[i];
        s32 flag;

        func_004A2178(&state->list, item, -1);
        item->row = &state->rows[i];
        libc_sprintf(item->text, D_0021FBA0, item->price);
        if (challenge_completed_count() >= item->price && item->price != -1) {
            item->locked = 0;
            func_005062D0(func_004A2798(&item->row->handle, 3), func_0045E850(item->name));
            func_005062D0(func_004A2798(&item->row->handle, 2), func_0045E850(item->choices[cheat_values[item->index]]));
            if (item->index == 2) {
                s32 on;
                s32 a, b, c;

                a = func_00499650(cheat_values[2] - 1, 1);
                b = func_00499650(cheat_values[2] - 1, 0);
                c = func_00499650(cheat_values[2] - 1, 2);
                func_00506760(func_004A2798(&item->row->handle, 9), a, b, b, c);
                a = func_00499650(cheat_values[3] - 1, 1);
                b = func_00499650(cheat_values[3] - 1, 0);
                c = func_00499650(cheat_values[3] - 1, 2);
                func_00506760(func_004A2798(&item->row->handle, 6), a, b, b, c);
                on = cheat_values[2] == 0;
                if (is_online_game == 0 && D_0021EE58 == 1 && cheat_values[3]) {
                    on = 0;
                }
                func_00506000(func_004A2798(&item->row->handle, 2), on);
                func_00506000(func_004A2798(&item->row->handle, 7), on ^ 1);
                func_00506000(func_004A2798(&item->row->handle, 4), extra_on(on));
            } else if (item->index == 9 && is_online_game == 0 && D_0021EE58 == 1) {
                item->locked = 1;
                func_005063C0(func_004A2798(&item->row->handle, 3), 0x80404040);
                func_005063C0(func_004A2798(&item->row->handle, 2), 0x80404040);
            }
        } else if (item->price != -1) {
            func_005062D0(func_004A2798(&item->row->handle, 3), func_0045E850(0x16F));
            func_005062D0(func_004A2798(&item->row->handle, 2), item->text);
            flag = 1;
            item->locked = flag;
            cheat_values[item->index] = 0;
        } else if (func_004FE208() >= 6) {
            func_005062D0(func_004A2798(&item->row->handle, 3), func_0045E850(item->name));
            func_005062D0(func_004A2798(&item->row->handle, 2), func_0045E850(item->choices[cheat_values[item->index]]));
            item->locked = 0;
        } else {
            func_005062D0(func_004A2798(&state->rows[i].handle, 3), func_0045E850(0x16F));
            func_005062D0(func_004A2798(&item->row->handle, 2), func_0045E850(0x328F));
            flag = 1;
            item->locked = flag;
            cheat_values[item->index] = 0;
        }
    }
}
