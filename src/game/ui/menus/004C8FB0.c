#include "common.h"
#include "names/game_data.h"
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
extern u8 vendor_menu[];
extern s32 func_004E7000(s32 *, s32, s32);
extern void func_00497980(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Message box callback: when confirmed is set, buys the selected item, starts the bolt countdown and
   plays a sound that depends on the item kind. */
void func_004C8FB0(s32 confirmed)
{
    Data *data;
    if (!confirmed)
        return;
    data = selected(&D_0030E494)->data;
    func_004E7000((s32 *)data, -1, 0);
    vendor_menu[0x13A9] = 1;
    vendor_menu[0x13A8] = 1;
    *(s32 *)(vendor_menu + 4) |= 5;
    if (data->kind == 1)
        func_00497980(0x38);
    else if (data->kind == 2)
        func_00497980(0x3A);
    else
        func_00497980(0x21);
    if ((u32)(data->kind - 4) < 2)
        vendor_menu[0x13AA] = 1;
}
