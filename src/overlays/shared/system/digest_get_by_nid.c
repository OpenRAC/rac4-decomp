#include "common.h"
#include "names/levels.h"

void func_L00_0051A970(s32);                           /* extern */
s32 obj_nid2sn();                            /* extern */

/* Gets a name for the id through `obj_nid2sn` and looks it up as a digest; the id is passed
   on in its register. */
void digest_get_by_nid(s32 id) {
    (void)id;
    func_L00_0051A970(obj_nid2sn());
}
