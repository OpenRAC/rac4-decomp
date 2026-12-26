#include "common.h"
#include "names/game.h"

void iop_module_list_init(s32);                               /* extern */
void iop_module_list_finish(s32);                               /* extern */

/* Finishes and then resets `count` IOP module lists, last first. */
void iop_module_lists_release(s32 lists, s32 count) {
    s32 list;
    s32 i;

    i = count - 1;
    if (i >= 0) {
        list = (i * 0x2338) + lists;
        do {
            i -= 1;
            iop_module_list_finish(list);
            iop_module_list_init(list);
            list -= 0x2338;
        } while (i >= 0);
    }
}
