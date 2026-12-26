/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

extern s32 evp_md_get_type(void *object);
extern s32 evp_md_get_pkey_type(void *object);
extern s32 obj_nid2sn_pal(u32 index);
extern s32 obj_nid2ln(u32 index);
extern s32 OBJ_NAME_add(s32 key, s32 flags, s32 value);

/* Registers a digest under its names and, when its signature type differs, adds that type's
   names as aliases. */
s32 evp_add_digest(void *object)
{
    u32 first = evp_md_get_type(object);
    s32 key = obj_nid2sn_pal(first);
    s32 result;
    u32 second;

    if (!OBJ_NAME_add(key, 1, (s32)object)) {
        return 0;
    }
    result = OBJ_NAME_add(obj_nid2ln(first), 1, (s32)object);
    if (result == 0) {
        return 0;
    }
    second = evp_md_get_pkey_type(object);
    if (first != second && second != 0) {
        if (!OBJ_NAME_add(obj_nid2sn_pal(second), 0x8001, key)) {
            return 0;
        }
        result = OBJ_NAME_add(obj_nid2ln(second), 0x8001, key);
    }
    return result;
}
