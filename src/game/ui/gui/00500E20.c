#include "common.h"

typedef struct {
    u8 pad0[0x2C];
    s32 *slots[12];
} Table;
typedef struct {
    s32 f0;
    Table *table;
} Owner;

/* Puts an element into slot index of the table when the slot is empty or its element's first word is not 4; returns 1 when it did. */
s32 func_00500E20(Owner *owner, u32 index, s32 *element) {
    s32 **slot;

    if (index < 12) {
        s32 **slots = owner->table->slots;
        slot = &slots[index];
        if (*slot == 0 || (**slot ^ 4) != 0) {
            *slot = element;
            return 1;
        }
    }
    return 0;
}
