#include "common.h"
#include "names/game.h"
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
extern s32 func_004E6FA0(Data *), gui_context_current(void);
extern const char *text_get(s32);
extern void D_004C8FB0(s32), func_00497980(s32), func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Handles confirm on the selected shop item: buys it at once when the count is 0 or less or the
   kind is 1, asks first otherwise, and plays sound 4 if func_004E6FA0 refuses. */
void func_004C9090(void)
{
    if (D_0030E494.count) {
        Data *data = selected(&D_0030E494)->data;
        if (func_004E6FA0(data)) {
            if (data->count <= 0 || data->kind == 1)
                D_004C8FB0(1);
            else {
                s32 context = gui_context_current();
                func_0049E790(context, text_get(0x8D0), D_004C8FB0, 3, 0, 0, 0, -1.0f);
            }
        } else
            func_00497980(4);
    }
}
