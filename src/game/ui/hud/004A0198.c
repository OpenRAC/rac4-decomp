#include "common.h"
#include "names/game.h"

extern s32 gui_element_set_text(s32, const char *);
typedef struct Type1 {
    char pad[0x4C];
    const char *f4C;
    char pad50[0x1B0];
} Type1;
extern Type1 D_00307254[];

/* Store the indexed label pointer and update its resource handle. */
void func_004A0198(s32 index, const char *text)
{
    Type1 *p = (Type1 *)((index << 9) + (u32)D_00307254);
    p->f4C = text;
    gui_element_set_text((index << 6) + 0x14000C, text);
}
