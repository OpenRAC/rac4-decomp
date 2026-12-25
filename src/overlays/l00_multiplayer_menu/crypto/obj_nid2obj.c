/* cflags: @ee29 -O2 -G0 */
#include "menu_index.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Returns the object for an id, from the built-in table below 0x8C or the added table. Returns
   null and records an error for an unknown id. */
void * obj_nid2obj(u32 nid)
{
    MenuIndexQuery query;
    MenuIndexResult *result;

    if (nid < 0x8CU) {
        if (nid != 0 && obj_nid_table[nid].active == 0) {
            ERR_put_error(8, 0x67, 0x65, 0, 0);
            return 0;
        }
        return &obj_nid_table[nid];
    }

    if (obj_added_table[0] == NULL) {
        return 0;
    }
    query.kind = 3;
    query.payload = query.payloadData;
    query.index = nid;
    result = (MenuIndexResult *)lh_retrieve(obj_added_table[0], (s32)&query);
    if (result != NULL) {
        return result->entry;
    }
    ERR_put_error(8, 0x67, 0x65, 0, 0);
    return 0;
}
