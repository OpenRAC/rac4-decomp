#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;
    u8 pad1C[0x24];
    u32 count;
} Counter;

s32 ssl3_message_add_bytes(Counter *object, s32 amount)
{
    object->state = 3;
    if (amount >= 0) {
        object->count += (u32)amount;
        return 0;
    }
    return amount;
}
