#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 lh_retrieve(void *self, s32 *key);
extern void **obj_bsearch(void **a0, void *a1, s32 a2, s32 a3, void *a4);
extern void obj_cmp(void);
extern void func_L00_0051CB18(void);
extern void *obj_added_table[];
extern u8 obj_sorted_object_list[];

/* Returns the id of an object: its own id field, or the one found in the added table or the
   sorted built-in list. */
s32 obj_obj2nid(void *object) {
    s32 key[2];
    void *sp10 = object;
    void *found_obj = object;
    s32 *entry;
    void **match;

    if (found_obj == NULL) {
        return 0;
    }
    if (*(s32 *)((u8 *)found_obj + 8) == 0) {
        if (obj_added_table[0] != NULL) {
            key[1] = (s32)found_obj;
            key[0] = 0;
            entry = (s32 *)lh_retrieve(obj_added_table[0], key);
            if (entry != NULL) {
                found_obj = (void *)entry[1];
                goto tail;
            }
        }
        match = obj_bsearch(&sp10, obj_sorted_object_list, 0x65, 4, (u8 *)obj_cmp);
        if (match == NULL) {
            return 0;
        }
        found_obj = *match;
    }
tail:
    return *(s32 *)((u8 *)found_obj + 8);
}
