#include "common.h"
typedef struct {
    s32 kind, other, count;
} Data;
typedef struct {
    s32 a, b;
    Data *data;
    char tail[12];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char gap[0x18];
    s32 count, index;
} List;
extern List D_0030E494;
extern u8 D_0030D188[];
extern s32 func_004E7000(s32 *, s32, s32);
extern void func_00497980(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
void func_004C8FB0(s32 arg0)
{
    Data *d;
    if (!arg0)
        return;
    d = selected(&D_0030E494)->data;
    func_004E7000((s32 *)d, -1, 0);
    D_0030D188[0x13A9] = 1;
    D_0030D188[0x13A8] = 1;
    *(s32 *)(D_0030D188 + 4) |= 5;
    if (d->kind == 1)
        func_00497980(0x38);
    else if (d->kind == 2)
        func_00497980(0x3A);
    else
        func_00497980(0x21);
    if ((u32)(d->kind - 4) < 2)
        D_0030D188[0x13AA] = 1;
}
