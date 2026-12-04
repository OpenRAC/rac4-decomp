#include "common.h"

typedef struct {
    s32 state;
    u8 p4[4];
    s32 remaining;
    s32 timestamp;
} Type1;

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);

static inline void update_remaining(Type1 *object, s32 state)
{
    if (object->state == state || object->state == state + 6) {
        --object->remaining;
    } else {
        object->remaining = 0;
    }
}

/* Set the state and update the remaining count or the timestamp for its mode. */
void func_L00_00773488(Type1 *object, s32 state)
{
    switch (state) {
        case 0:
        case 1:
            break;
        case 3:
            update_remaining(object, 3);
            break;
        case 4:
            update_remaining(object, 4);
            break;
        case 5:
            update_remaining(object, 5);
            break;
        case 6:
            update_remaining(object, 6);
            break;
        case 7:
            update_remaining(object, 7);
            break;
        case 2:
            update_remaining(object, 2);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            object->timestamp = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            break;
        default:
            state = 0;
            break;
    }
    object->state = state;
}
