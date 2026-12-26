#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *data;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
} Object;

extern u8 *moby_array_start;
extern u8 *moby_array_end;

/* The number of an object: its own one for kind 0x2075, else its place in the pool; -1 for none. */
s32 moby_get_pool_number(void *unused, Object *object) {
    s32 result = -1;
    u8 *entry;
    s32 index;

    if (object == NULL) {
        return -1;
    }
    if (object->kind == 0x2075) {
        result = *(s32 *)(object->data + 0x2EC);
    } else {
        for (entry = moby_array_start, index = 0; entry != moby_array_end; entry += 0x100, index++) {
            if (entry == (u8 *)object) {
                result = index;
                break;
            }
        }
    }
    return result;
}
