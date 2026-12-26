#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x85C];
    s32 count;
    u8 pad860[0x10E70 - 0x860];
    s32 shown;
    s32 first;
} List;

/* Scrolls a list to a line: -1 is the start, -2 the last page. */
void mp_list_box_set_first_visible(List *list, s32 line) {
    if (line == -1) {
        list->first = 0;
    } else if (line == -2) {
        list->first = list->count - list->shown;
    } else if (line >= 0 && line <= list->count) {
        list->first = line;
    }
}
