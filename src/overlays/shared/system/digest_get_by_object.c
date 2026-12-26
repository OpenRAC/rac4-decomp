#include "common.h"
#include "names/levels.h"

void digest_get_by_nid(s32);                           /* extern */
s32 obj_obj2nid();                            /* extern */

/* Gets the id of an object through `obj_obj2nid` and returns nothing of its own, passing the
   id to the digest lookup. */
void digest_get_by_object(s32 object) {
    (void)object;
    digest_get_by_nid(obj_obj2nid());
}
