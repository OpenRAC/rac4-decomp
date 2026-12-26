#include "common.h"
#include "names/game.h"

extern s32 squad_get(void);

// Returns the byte at offset 0x1F4 of the object `squad_get` yields, offset by arg0.
u8 squad_item_is_owned(s32 arg0) {
    return ((u8 *)(squad_get() + arg0))[0x1F4];
}
