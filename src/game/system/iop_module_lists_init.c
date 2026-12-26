#include "common.h"
#include "names/game.h"

void iop_module_list_init(s32);                               /* extern */

/* Resets `count` consecutive IOP module lists. */
void iop_module_lists_init(s32 lists, s32 count) {
    s32 remaining;
    s32 list;

    if (count > 0) {
        list = lists;
        remaining = count;
        do {
            remaining -= 1;
            iop_module_list_init(list);
            list += 0x2338;
        } while (remaining != 0);
    }
}
