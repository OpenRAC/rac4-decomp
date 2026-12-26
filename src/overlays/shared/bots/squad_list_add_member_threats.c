#include "common.h"
#include "names/levels.h"

extern u8 *func_005A16E8(void);
extern s32 moby_list_add(void *, s32);

/* Fetches a record with func_005A16E8 and adds to the list each of its eight entries whose time
   value is above the threshold at +0x4C. */
void squad_list_add_member_threats(void *unused, void *list) {
    u8 *record;
    s32 *ids;
    f32 *times;
    s32 i;
    s32 id;

    record = func_005A16E8();
    if (record != 0) {
        times = (f32 *)(record + 0x70);
        ids = (s32 *)(record + 0x50);
        i = 7;
        do {
            id = *ids;
            if ((id != 0) && (*(f32 *)(record + 0x4C) < *times)) {
                moby_list_add(list, id);
            }
            times++;
            ids++;
            i--;
        } while (i >= 0);
    }
}
