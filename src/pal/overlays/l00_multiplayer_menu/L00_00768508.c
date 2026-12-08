#include "common.h"

typedef struct Item {
    s32 type;
    u32 id;
    s32 msg;
    char text[0x34];
} Item;

typedef struct ItemList {
    Item b;
    s32 msg2;
    s32 count;
    const char **opts;
    s32 x4C;
} ItemList;

typedef struct Desc {
    Item b;
    s32 x40;
    s32 count;
    Item *items[96];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *x58;
    u8 pad5C[0x23C - 0x5C];
    s32 x23C;
    s32 x240;
    u8 pad244[0x24C - 0x244];
    void *x24C;
    u8 pad250[0x268 - 0x250];
    s32 x268;
    s32 x26C;
    u8 pad270[0x278 - 0x270];
    f32 x278;
    f32 x27C;
} Menu;

extern void *func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(Item *, u32, s32, char *);
extern void func_L00_0071EE50(Menu *, Desc *);
extern const char *func_0045E850(s32 id);
extern const char *func_L00_006F9340(s32);
extern s32 func_L00_00764660(void);
extern s32 *func_L00_00764668(void);
extern u8 D_004C07B8[];

static inline void item_init(Item *it, u32 id, s32 msg, char *text)
{
    it->type = -1;
    func_L00_0071ADF0(it, id, msg, text);
}

static inline void list_init(ItemList *p, u32 id, s32 msg, char *text, s32 msg2, s32 count, const char **opts)
{
    item_init(&p->b, id, msg, text);
    p->msg2 = msg2;
    p->b.type = 2;
    p->count = count;
    p->opts = opts;
    p->x4C = 0;
}

// Build a menu with two option lists (ten fixed entries, then a counted list) and set its layout fields.
Menu *func_L00_00768508(Menu *self)
{
    func_L00_0071AEF0(self);
    self->x240 = 0x53000000;
    self->x23C = 0x24;
    self->x24C = (u8 *)self + 0x280;
    self->x58 = D_004C07B8;
    {
        const char *o[10] = {
            func_L00_006F9340(0), func_L00_006F9340(1), func_L00_006F9340(2),
            func_L00_006F9340(3), func_L00_006F9340(4), func_L00_006F9340(5),
            func_L00_006F9340(6), func_L00_006F9340(7), func_L00_006F9340(8),
            func_L00_006F9340(9)
        };
        ItemList A;
        ItemList B;
        Desc d;
        Desc *dp;

        list_init(&A, 0x10, self->x240 | 0x1A, (char *)func_0045E850(0x1631), self->x240 | 0x18, 10, o);
        list_init(&B, 0xD, self->x240 | 0x19, (char *)func_0045E850(0x1632), self->x240 | 0x17,
                  func_L00_00764660(), (const char **)func_L00_00764668());

        dp = &d;
        item_init(&dp->b, 0xFFFFFFFF, 0, 0);
        dp->x40 = -1;
        d.count = 2;
        d.items[0] = &A.b;
        d.items[1] = &B.b;
        func_L00_0071EE50(self, dp);
    }
    self->x26C = 2;
    self->x278 = 0.5f;
    self->x27C = 0.5f;
    self->x268 = 0;
    return self;
}
