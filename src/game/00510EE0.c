#include "common.h"

extern void *func_00488C98(s32);

typedef struct Type2 {
    s32 f0;
    void *(*f4)(void *);
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    void *(*f18)(void *);
} Type2;

typedef struct Type1 {
    u8 pad0[0xB8];
    struct Type1 *fB8;
} Type1;

/* Resolves an object via its vtable f18, or walks up to 8 parent links and invokes vtable f4. */
void *func_00510EE0(Type1 *arg0) {
    void *res = NULL;
    Type2 *vt;
    Type1 *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    if (func_00488C98((s32)arg0) != NULL) {
        res = ((Type2 *)func_00488C98((s32)arg0))->f18(arg0);
        if (res != NULL) {
            return res;
        }
    }
    arg0 = ((p1 = arg0->fB8) != NULL) ?
           (((p2 = p1->fB8) != NULL) ?
            (((p3 = p2->fB8) != NULL) ?
             (((p4 = p3->fB8) != NULL) ?
              (((p5 = p4->fB8) != NULL) ?
               (((p6 = p5->fB8) != NULL) ?
                (((p7 = p6->fB8) != NULL) ?
                 (((p8 = p7->fB8) == NULL) ? p7 : p8)
                : p6)
               : p5)
              : p4)
             : p3)
            : p2)
           : p1)
          : arg0;
    vt = (Type2 *)func_00488C98((s32)arg0);
    if (vt != NULL) {
        res = vt->f4(arg0);
    }
    return res;
}
