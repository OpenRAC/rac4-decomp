/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 obj_name_table[];
extern s32 func_L00_004F8888(void *, void *);
extern s32 obj_name_hash(s32 *);
extern s32 obj_name_cmp(s32 **, s32 **);

/* Lazily creates `obj_name_table` through func_L00_004F8888; returns 1 if it exists or was created. */
s32 func_L00_0051C080(void) {
    if (obj_name_table[0] != 0) {
        return 1;
    }
    obj_name_table[0] = func_L00_004F8888(obj_name_hash, obj_name_cmp);
    return obj_name_table[0] != 0;
}
