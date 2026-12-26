#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[8];
    u8 reopen_menu;
} VrCourseState;

/* from rac3-decomp's func_L03_0032C8F8 */
s32 vr_course_consume_reopen_menu(VrCourseState *s) {
    if (s->reopen_menu != 0) {
        s->reopen_menu = 0;
        return 1;
    }
    return 0;
}
