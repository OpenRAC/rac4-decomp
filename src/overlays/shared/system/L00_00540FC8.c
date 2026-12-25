#include "common.h"
#include "names/levels.h"

void func_L00_00540F98(s32);                           /* extern */
s32 obj_obj2nid();                            /* extern */

/* Gets the id of an object through `obj_obj2nid` and returns nothing of its own, passing the
   id to the digest lookup. */
void func_L00_00540FC8(s32 object) {
    (void)object;
    func_L00_00540F98(obj_obj2nid());
}
