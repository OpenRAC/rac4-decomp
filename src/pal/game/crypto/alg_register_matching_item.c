/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/game.h"

typedef struct Type3 {
    char _p0[0x10];
    void **f10;
} Type3;

struct MenuTransferTableEntry {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    Type3 *f10;
};

extern u8 D_003CD188[];
extern u8 D_003CD1A4[];
extern s32 entry_list_append(void *, s32, s32);

/* Finds the first entry of the list (ended by a D_003CD188 entry) whose words 0, 4 and 0xC equal
 * (kind, a, b); when the end entry has a slot for it, appends a D_003CD1A4 pair for that entry to o. */
s32 alg_register_matching_item(void *o, void *kind, s32 a, s32 b, const MenuTransferTableEntry *const *list)
{
    s32 found = -1;
    s32 i = 0;
    s32 last;

    do {
        last = i;
        if (list[i] == NULL) {
            return 0;
        }
        if (found == -1 && list[i]->f0 == kind && list[i]->f4 == a && list[i]->fC == b) {
            found = i;
        }
    } while (list[i++]->f0 != D_003CD188);

    if (found == -1) {
        return 0;
    }
    if (list[last]->f10->f10[found] == NULL) {
        return 0;
    }
    return entry_list_append(o, (s32)D_003CD1A4, (s32)list[found]->f10->f10 + 0x14);
}
