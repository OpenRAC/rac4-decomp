#include "common.h"
#include "object_record_lookup.h"

typedef struct Item {
    u8 pad0[0x4];
    s32 x4;
    s32 x8;
} Item;

typedef struct Row {
    u8 pad0[0x8];
    Item *x8;
    u8 padC[0xC];
} Row;

typedef struct List {
    u8 pad0[0x34];
    Row *rows;
    u8 pad38[0x1C];
    s32 cursor;
} List;

typedef struct Page {
    u8 pad0[0xAB4];
    List list;
    u8 padB0C[0x24];
} Page;

typedef struct Hook {
    void (*start)(s32, s32, s32);
    s32 x4;
    s32 (*ready)(void);
} Hook;

extern Page D_0030B9D8[];
extern s32 D_0021EE54, D_0021EE58, D_0021DE98;
extern u8 D_0021F9DA, D_0021F9D9, D_0021F9D8;
extern void func_00498CF8(void);
extern void func_004C5B20(void);
extern void func_0046A290(s32);
extern void func_0045CA60(s32, s32, s32);

static inline Row *rowAt(Page *p, s32 idx)
{
    List *l = &p->list;

    if (idx < 0) {
        idx = l->cursor;
    }
    if (idx < 0) {
        return 0;
    }
    return &l->rows[idx];
}

// Takes the item of the cursor row of page 0, clears the three flag bytes and
// calls func_00498CF8 and func_004C5B20. When D_0021DE98 % 20 is 1 it calls
// func_0046A290(item->x4); otherwise it calls the start callback of the 0x208A
// record from func_0046D428 when both callbacks exist and ready() is nonzero,
// else func_0045CA60.
void func_004C8360(void)
{
    Item *item = rowAt(D_0030B9D8, -1)->x8;
    s32 world = 1;
    s32 lvl;
    s32 id;
    Hook *hook;

    D_0021F9DA = 0;
    D_0021F9D8 = 0;
    D_0021F9D9 = 0;
    func_00498CF8();
    func_004C5B20();
    lvl = D_0021DE98 % 20;
    if (D_0021EE54 == 0 && D_0021EE58 == 1) {
        world = 21;
    }
    id = item->x4;
    if (lvl == 1) {
        func_0046A290(id);
        return;
    }
    hook = func_0046D428(0x208A, 0, 0x14);
    if (hook && hook->start && hook->ready && hook->ready()) {
        hook->start(world, id, 1);
        return;
    }
    func_0045CA60(world, 1, id);
}
