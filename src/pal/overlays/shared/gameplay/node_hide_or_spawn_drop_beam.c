/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void node_set_drop_beam_delay(void *, s32);
#include "pal/l01_0046DD08.h"
extern void node_hide(void *, s32);

// When the linked object's +0x2DD flag is set run `node_hide` and stop.
// Otherwise, if +0x2FC is zero, call the callback registered under id 0x277E (if
// any); finish with `node_set_drop_beam_delay`(object, 0x64).
void node_hide_or_spawn_drop_beam(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    void **table;
    void (*callback)(void *);
    if (linked[0x2DD] != 0) {
        node_hide(object, 1);
        return;
    }
    if (*(s32 *)(linked + 0x2FC) == 0) {
        table = class_vtable_get(0x277E, 0, 4);
        if (table != 0 && *table != 0) {
            callback = (void (*)(void *))*table;
            callback(object);
        }
    }
    node_set_drop_beam_delay(object, 0x64);
}
