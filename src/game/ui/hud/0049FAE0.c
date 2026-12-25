#include "common.h"
#include "names/game.h"
typedef struct {
    u8 f0;
    char p1[11];
} Type1;
typedef struct {
    char p0[0x2C];
    s32 f2C;
    char p30[12];
    Type1 *f3C;
    char p40[0x1C0];
} Type2;
extern Type2 D_00307254[];
extern s32 gui_context_current(void);
extern s32 gui_element_set_color(u32, u32);

static inline u32 add(u32 a, u32 b)
{
    return a + b;
}

/* Restores the unselected color of the current list's selected row, gray or darker depending on
   the item's first byte. */
void func_0049FAE0(void)
{
    s32 context = gui_context_current();
    Type2 *list = &D_00307254[context];
    s32 row = list->f2C;
    if (list->f3C[row].f0)
        gui_element_set_color(add((u32)context << 6, add((u32)row << 1, 0x14000E)),
                      0x80808080);
    else
        gui_element_set_color(add((u32)context << 6, add((u32)row << 1, 0x14000E)),
                      0x80404040);
}
