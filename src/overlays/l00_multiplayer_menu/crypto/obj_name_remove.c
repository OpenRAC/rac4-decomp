/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 obj_name_table[];
extern s32 *obj_name_free_funcs[];
extern void *lh_delete();
extern void func_004FAD28(s32);

/* Removes a name of the given type from the table, runs the type's free function and frees the
   record. Returns 1 if it was found. */
s32 obj_name_remove(s32 name, s32 type) {
    s32 query[3];
    s32 *entry;
    s32 *funcs;
    void (*free_fn)(s32, s32, s32);

    if (obj_name_table[0] == 0) {
        return 0;
    }
    type = type & 0xFFFF7FFF;
    query[2] = name;
    query[0] = type;
    entry = lh_delete(obj_name_table[0], query);
    if (entry != 0) {
        funcs = obj_name_free_funcs[0];
        if (funcs != 0 && type < funcs[0]) {
            free_fn = (void (*)(s32, s32, s32))((s32 *)funcs[1])[type];
            free_fn(entry[2], entry[0], entry[3]);
        }
        func_004FAD28((s32)entry);
        return 1;
    }
    return 0;
}
