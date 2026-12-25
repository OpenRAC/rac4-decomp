/* cflags: @ee29 -O2 -G0 */
#include "common.h"

#include "menu_index.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void ERR_put_error(s32 group, s32 code, s32 reason, const char *file, s32 line);

/* Look up the selected menu slot's second value. */
s32 func_L00_0051C9C8(u32 index)
{
    MenuIndexQuery query;
    MenuIndexResult *result;

    if (index < 0x8CU) {
        if (index != 0 && obj_nid_table[index].active == 0) {
            ERR_put_error(8, 0x66, 0x65, NULL, 0);
            return 0;
        }
        return obj_nid_table[index].value;
    }

    if (obj_added_table[0] == NULL) {
        return 0;
    }
    query.kind = 3;
    query.payload = query.payloadData;
    query.index = index;
    result = (MenuIndexResult *)lh_retrieve(obj_added_table[0], (s32)&query);
    if (result != NULL) {
        return result->entry->value;
    }
    ERR_put_error(8, 0x66, 0x65, NULL, 0);
    return 0;
}
