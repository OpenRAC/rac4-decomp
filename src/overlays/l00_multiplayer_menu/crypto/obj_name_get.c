/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 type;
    s32 alias;
    const char *name;
    const char *data;
} ObjName;

extern s32 obj_name_table[];
extern s32 lh_retrieve(void *self, s32 a1);
extern s32 func_L00_0051C080(void);

/* Looks up a name of the given type and returns its data, following up to ten aliases unless bit
   0x8000 of the type asks for the alias itself. C adapted from rac3-decomp's func_L39_004E03B8. */
const char *obj_name_get(const char *name, s32 type)
{
    ObjName query;
    ObjName *entry;
    s32 depth = 0;
    s32 keep_alias;

    if (name == 0) {
        return 0;
    }
    if (obj_name_table[0] == 0 && !func_L00_0051C080()) {
        return 0;
    }
    keep_alias = type & 0x8000;
    type &= ~0x8000;
    query.name = name;
    query.type = type;
    for (;;) {
        entry = (ObjName *)lh_retrieve((void *)obj_name_table[0], (s32)&query);
        if (entry == 0) {
            return 0;
        }
        if (entry->alias && !keep_alias) {
            if (++depth > 10) {
                return 0;
            }
            query.name = entry->data;
        } else {
            return entry->data;
        }
    }
}
