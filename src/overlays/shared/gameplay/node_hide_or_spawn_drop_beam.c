#include "common.h"
#include "names/levels.h"

extern void func_004CF5C0(void *, s32);
extern void **func_L00_005DEBD0(s32, s32, s32);
extern void node_hide(void *, s32);

// When the linked object's +0x2DD flag is set run `node_hide` and stop.
// Otherwise, if +0x2FC is zero, call the callback registered under id 0x277E (if
// any); finish with func_004CF5C0(object, 0x78).
void node_hide_or_spawn_drop_beam(u8 *object) {
    u8 *linked = *(u8 **)(object + 0xAC);
    void **table;
    void (*callback)(void *);
    if (linked[0x2DD] != 0) {
        node_hide(object, 1);
        return;
    }
    if (*(s32 *)(linked + 0x2FC) == 0) {
        table = func_L00_005DEBD0(0x277E, 0, 4);
        if (table != 0 && *table != 0) {
            callback = (void (*)(void *))*table;
            callback(object);
        }
    }
    func_004CF5C0(object, 0x78);
}
