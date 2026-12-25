#include "common.h"
#include "names/game.h"

typedef struct Type2 Type2;
typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x54];
    s32 f54;
};
struct Type2 {
    char _p0[0x8];
    const char *f8;
};

s32 ui_id_offset(s32 *, s32);
s32 func_004CFAC8(const char *);
s32 gui_element_set_text(s32, const char *);
s32 gui_element_set_color(s32, s32);

/* Row callback of the help log: sets the row's text and its color, highlighted when selected. */
void func_004CF860(Type1 *arg0, Type2 *arg1, s32 arg2)
{
    s32 temp_s0;
    s32 *temp_s2;
    const char *temp_s3;

    temp_s2 = (s32 *)((char *)arg1 + 4);
    temp_s3 = arg1->f8;
    gui_element_set_text(ui_id_offset(temp_s2, 2), temp_s3);
    if (arg2 == arg0->f54) {
        gui_element_set_color(ui_id_offset(temp_s2, 2), 0x80D0D0D0);
    } else {
        temp_s0 = ui_id_offset(temp_s2, 2);
        gui_element_set_color(temp_s0, func_004CFAC8(temp_s3));
    }
}
