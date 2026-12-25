#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 func_0011A2DC();
extern s32 libc_strcmp(void *, const u8 *);

/* Compares two added-object index records by index kind, then by the object's DER bytes, short
   name, long name or id. */
s32 add_cmp(s32 *a, s32 *b) {
    s32 ret;
    s32 *obj_a;
    s32 *obj_b;

    ret = a[0] - b[0];
    if (ret != 0) {
        return ret;
    }
    obj_a = (s32 *)a[1];
    obj_b = (s32 *)b[1];
    switch (a[0]) {
    case 0:
        ret = obj_a[3] - obj_b[3];
        if (ret != 0) {
            return ret;
        }
        return func_0011A2DC(obj_a[4], obj_b[4], obj_a[3]);
    case 1:
        if (obj_a[0] == 0) {
            return -1;
        }
        if (obj_b[0] == 0) {
            return 1;
        }
        return libc_strcmp((void *)obj_a[0], (u8 *)obj_b[0]);
    case 2:
        if (obj_a[1] == 0) {
            return -1;
        }
        if (obj_b[1] == 0) {
            return 1;
        }
        return libc_strcmp((void *)obj_a[1], (u8 *)obj_b[1]);
    case 3:
        return obj_a[2] - obj_b[2];
    }
    return 1;
}
