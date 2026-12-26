#include "common.h"
#include "names/game.h"

// Call the virtual method at offset 0x1C on the object's f4 field.
void icon_source_set_key(void *arg0, s32 arg1) {
    (*(void (**)(void *, s32, s32))((char *)*(u32 *)((char *)arg0 + 4) + 0x1C))(arg0, arg1, 0);
}
