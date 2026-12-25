/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x5C];
    s32 f60;
};

s32 gui_element_set_alignment_by_id_level(s32, s32, s32);

/* Maps -1, 1, 0 to alignment codes 1, 2, 3 and applies it to the value element. */
void func_L00_00714818(Type1 *spinner, s32 alignment) {
    s32 temp_a0;
    s32 var_a1;

    var_a1 = alignment;
    switch (var_a1) {
    case -1:
        var_a1 = 1;
        break;
    case 1:
        var_a1 = 2;
        break;
    case 0:
        var_a1 = 3;
        break;
    }
    temp_a0 = spinner->f60;
    if (temp_a0 != 0) {
        gui_element_set_alignment_by_id_level(temp_a0, var_a1, 3);
    }
}
