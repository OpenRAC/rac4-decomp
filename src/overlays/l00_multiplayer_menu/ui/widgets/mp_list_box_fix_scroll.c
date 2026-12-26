#include "common.h"
#include "names/levels.h"
typedef struct { char pad[0x85c]; s32 count; char pad2[0x10a60-0x860]; s32 a; char pad3[0x10e70-0x10a64]; s32 b, c; } MpListBox;
static inline s32 plus(s32 a, s32 b) { return a + b; }
/* Clamps the cursor to the entry count and the first visible row so that the cursor stays on
   screen. */
void mp_list_box_fix_scroll(MpListBox *list) {
    if (list->count - 1 < list->a) list->a = list->count - 1;
    if (list->count - list->b < list->c) list->c = list->count - list->b;
    if (list->c > list->a) list->c = list->a;
    if (list->c < plus(list->a, 1) - list->b) list->c = plus(list->a, 1) - list->b;
    if (list->c < 0) list->c = 0;
}
