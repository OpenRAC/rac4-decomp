#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 x0;
    u8 pad1[0x3];
    s32 x4;
} Item;

typedef struct Row {
    u8 pad0[0x8];
    Item *x8;
    u8 padC[0xC];
} Row;

typedef struct List {
    u8 pad0[0x34];
    Row *rows;
    u8 pad38[0x18];
    s32 count;
    s32 cursor;
} List;

typedef struct Page {
    u8 pad0[0xAB4];
    List list;
    u8 padB0C[0x24];
} Page;

extern Page challenge_menus[];
extern s32 current_level;
extern s32 current_challenge_index;
extern s32 D_00241C00[];
extern s32 gui_context_current(void);
extern void func_00497980(s32);
extern void challenge_menu_start_selected(void);
extern void challenge_menu_start_confirmed(s32);
extern const char *func_0045E850(s32);
extern void func_0049F4C8(s32 mode, const char *text, void (*callback)(s32),
                          s32 buttons, s32 f4, s32 f5, s32 f6, f32 timeout);

static inline Row *rowAt(List *l)
{
    if (l->cursor < 0) {
        return 0;
    }
    return &l->rows[l->cursor];
}

// On the current page, when its list holds rows, looks at the item of the
// cursor row: a set flag byte gives func_00497980(4). Otherwise, when
// `current_level` % 20 != 1 it opens message box 0x3056; when the selected id
// `current_challenge_index` differs from the item's id it calls `challenge_menu_start_selected` if the id is
// -1, or below 8 while D_00241C00[0] is 1, else opens 0x3057; when it is the
// item's own id it opens 0x305B. Each box comes after func_00497980(7).
void challenge_menu_select_row(void)
{
    Page *menu = &challenge_menus[gui_context_current()];
    List *list = &menu->list;
    Item *data;
    s32 message;
    s32 otherLevel;
    s32 current;
    s32 differs;

    if (list->count <= 0) {
        return;
    }
    data = rowAt(list)->x8;
    if (data->x0 == 0) {
        otherLevel = current_level % 20 != 1;
        if (!otherLevel) {
            differs = current_challenge_index != data->x4;
        }
        current = current_challenge_index;
        if (otherLevel) {
            func_00497980(7);
            message = 0x3056;
        } else if (differs) {
            if (current == -1 || (current < 8 && D_00241C00[0] == 1)) {
                challenge_menu_start_selected();
                return;
            }
            func_00497980(7);
            message = 0x3057;
        } else {
            func_00497980(7);
            message = 0x305B;
        }
        func_0049F4C8(4, func_0045E850(message), challenge_menu_start_confirmed, 3, 0, 0, 0, -1.0f);
    } else {
        func_00497980(4);
    }
}
