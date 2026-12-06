/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    void *x0;
    s32 x4;
    void **x8;
    void *xC;
} Inner;

typedef struct {
    u8 pad00[0xC];
    Inner *xC;
} Obj;

extern void func_L00_004FB228(void *);
extern void func_L00_00517468(void *);

// Frees the object's table: each of its entries, the entry array, the extra buffer,
// the owned object (through func_L00_00517468) and finally the table itself.
void func_L00_0053CED8(Obj *obj)
{
    Inner *p = obj->xC;
    s32 i;

    for (i = 0; i < p->x4; i++) {
        if (p->x8[i] != NULL) {
            func_L00_004FB228(p->x8[i]);
        }
    }
    if (p->x8 != NULL) {
        func_L00_004FB228(p->x8);
    }
    if (p->xC != NULL) {
        func_L00_004FB228(p->xC);
    }
    if (p->x0 != NULL) {
        func_L00_00517468(p->x0);
    }
    func_L00_004FB228(p);
}
