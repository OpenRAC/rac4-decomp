/* cflags: -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 obj_obj2nid(void *);
extern void digest_get_by_nid(s32);

/* Gets the id of an object through `obj_obj2nid` and returns nothing of its own, passing the
   id to the digest lookup. */
void digest_get_by_object(void *record)
{
    digest_get_by_nid(obj_obj2nid(record));
}
