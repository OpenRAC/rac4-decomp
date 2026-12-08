#include "common.h"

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

extern Page D_0030B9D8[];
extern s32 D_0021DE98;
extern s32 D_0021F218;
extern s32 D_00241C00[];
extern s32 func_00505B20(void);
extern void func_00497980(s32);
extern void func_004C8360(void);
extern void func_004C7670(s32);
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
// D_0021DE98 % 20 != 1 it opens message box 0x3056; when the selected id
// D_0021F218 differs from the item's id it calls func_004C8360 if the id is
// -1, or below 8 while D_00241C00[0] is 1, else opens 0x3057; when it is the
// item's own id it opens 0x305B. Each box comes after func_00497980(7).
void func_004C84D0(void)
{
    Page *p = &D_0030B9D8[func_00505B20()];
    List *l = &p->list;
    Item *item;
    s32 msg;
    s32 otherLevel;
    s32 sel;
    s32 differs;

    if (l->count <= 0) {
        return;
    }
    item = rowAt(l)->x8;
    if (item->x0 == 0) {
        otherLevel = D_0021DE98 % 20 != 1;
        if (!otherLevel) {
            differs = D_0021F218 != item->x4;
        }
        sel = D_0021F218;
        if (otherLevel) {
            func_00497980(7);
            msg = 0x3056;
        } else if (differs) {
            if (sel == -1 || (sel < 8 && D_00241C00[0] == 1)) {
                func_004C8360();
                return;
            }
            func_00497980(7);
            msg = 0x3057;
        } else {
            func_00497980(7);
            msg = 0x305B;
        }
        func_0049F4C8(4, func_0045E850(msg), func_004C7670, 3, 0, 0, 0, -1.0f);
    } else {
        func_00497980(4);
    }
}
