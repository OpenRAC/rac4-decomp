#include "common.h"

/* Looks up a record for the argument, marks it, and stores the argument in the first free slot of the sub-record's table, then adds the record's value to the total. */
extern void *func_005A16E8(void *);
extern void *func_L00_005EAC30(void *);

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 *f50[8];
} Type1;

void func_L01_005A2D10(u8 *arg0) {
    u8 *self = arg0;
    u8 *rec = func_005A16E8(self);
    Type1 *p;
    s32 i;

    if (rec == NULL) {
        return;
    }
    if (*(void **)(rec + 0x10) == NULL) {
        return;
    }
    if (*(s16 *)(rec + 0x16) == 2) {
        return;
    }
    *(s16 *)(rec + 0x16) = 2;
    p = func_L00_005EAC30(*(void **)(rec + 0x10));
    if (p == NULL) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (p->f50[i] == 0) {
            p->f50[i] = self;
            break;
        }
    }
    p->f4C += *(s32 *)(rec + 0x40);
}
