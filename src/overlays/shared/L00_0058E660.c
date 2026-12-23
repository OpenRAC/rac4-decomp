#include "actor_table.h"
#include "vu0.h"

extern void func_L00_0058E5D0(void *, vu0_q *, f32);

// Store the value and run the follow-up for the indexed actor.
void func_L00_0058E660(s32 index, vu0_q *point, f32 value, f32 rate) {
    u8 *entry = ACTOR_ENTRY(index);
    u8 *object = ENTRY_OBJECT(entry);
    if (OBJECT_BUSY(object) == 0) {
        u8 *field = OBJECT_PARAMS(object);
        *(f32 *)(field + 0x1F4) = value;
        func_L00_0058E5D0(object, point, rate);
    }
}
