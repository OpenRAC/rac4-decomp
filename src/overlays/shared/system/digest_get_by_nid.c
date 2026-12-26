#include "common.h"
#include "names/levels.h"

void obj_name_get_digest(s32);                           /* extern */
s32 obj_nid2sn();                            /* extern */

/* Gets a name for the id through `obj_nid2sn` and looks it up as a digest; the id is passed
   on in its register. */
void digest_get_by_nid(s32 id) {
    (void)id;
    obj_name_get_digest(obj_nid2sn());
}
