#include "common.h"

/* Looks up a record for the argument, marks it, and stores the argument in the first free slot of the sub-record's table, then adds the record's value to the total. */
extern void *func_005A16E8(void *);
extern void *func_L00_005EAC30(void *);

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 *f50[8];
} Type1;

void func_L01_005A2D10(u8 *object) {
    u8 *self = object;
    u8 *record = func_005A16E8(self);
    Type1 *target_record;
    s32 i;

    if (record == NULL) {
        return;
    }
    if (*(void **)(record + 0x10) == NULL) {
        return;
    }
    if (*(s16 *)(record + 0x16) == 2) {
        return;
    }
    *(s16 *)(record + 0x16) = 2;
    target_record = func_L00_005EAC30(*(void **)(record + 0x10));
    if (target_record == NULL) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (target_record->f50[i] == 0) {
            target_record->f50[i] = self;
            break;
        }
    }
    target_record->f4C += *(s32 *)(record + 0x40);
}
