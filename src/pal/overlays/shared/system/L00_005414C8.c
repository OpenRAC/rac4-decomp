/* cflags: -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 obj_obj2nid(void *);
extern void func_L00_00540F98(s32);

/* Gets the id of an object through `obj_obj2nid` and returns nothing of its own, passing the
   id to the digest lookup. */
void func_L00_005414C8(void *record)
{
    func_L00_00540F98(obj_obj2nid(record));
}
