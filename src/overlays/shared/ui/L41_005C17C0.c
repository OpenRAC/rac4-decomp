#include "common.h"

typedef struct Type2 {
    s32 f0[5];
    s32 f14;
} Type2;

typedef struct Type1 {
    s32 f0;
    Type2 *f4;
} Type1;

typedef struct Type4 {
    s32 f0[5];
    s32 (*f14)(void *, s32);
} Type4;

typedef struct Type3 {
    s32 f0;
    s32 f4;
    Type4 *f8;
    u32 fC_0 : 1;
} Type3;

extern Type1 D_00223478[];
extern s32 D_00220468;
Type1 *func_L00_00698D80(void);
Type3 *func_L00_00698288(s32, s32);

/* Finds a UI element by key on the current page and, when it is of the wanted type, stores its
   low flag bit in the output; returns 1 on success. */
s32 func_L41_005C17C0(s32 element_id, u8 *flag) {
    Type1 *page_owner;
    Type2 *t;
    s32 page;
    Type3 *obj;
    Type3 *found;
    s32 ret = 0;

    if (D_00223478->f4 != 0) {
        page_owner = D_00223478;
    } else {
        page_owner = func_L00_00698D80();
    }
    t = page_owner->f4;
    page = 0;
    if (t != 0) {
        page = t->f0[t->f14];
    }
    obj = func_L00_00698288(page, element_id);
    if (obj != 0 && obj->f8->f14(obj, D_00220468) != 0) {
        found = obj;
    } else {
        found = 0;
    }
    if (found != 0) {
        *flag = found->fC_0;
        ret = 1;
    }
    return ret;
}
