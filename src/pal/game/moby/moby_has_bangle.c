#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad[0x2E];
    s16 offset;
} Data;
typedef struct {
    u8 pad[0x24];
    Data *data;
} Object;
/* Returns whether the moby's class has an entry for bangle a1: a bangle table exists and the
   entry is not 0xFF. */
s32 moby_has_bangle(Object *obj, s32 index) {
    Data *data = obj->data;
    s32 offset = data->offset;
    u8 *table;
    if (!offset)
        return 0;
    table = (u8 *)data + offset * 16;
    return table[index + 1] != 0xff;
}
