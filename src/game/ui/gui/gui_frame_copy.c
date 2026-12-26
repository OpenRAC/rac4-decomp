#include "common.h"
#include "names/game.h"

extern s32 gui_element_copy(void *, void *);

// Asks source's vtable slot 0x14 (source and 1); when it accepts, runs `gui_element_copy` and copies 8 bytes at 0x40 from source to destination, returning 1; otherwise returns 0.
s32 gui_frame_copy(void *destination, void *source) {
    typedef struct {
        u64 v;
    } __attribute__((packed)) u64p;
    void *vt;
    s32 (*fn)(void *, s32);

    vt = *(void **)((u8 *)source + 8);
    fn = *(s32 (**)(void *, s32))((u8 *)vt + 0x14);
    if (fn(source, 1) != 0) {
        gui_element_copy(destination, source);
        *(u64p *)((u8 *)destination + 0x40) = *(u64p *)((u8 *)source + 0x40);
        return 1;
    }
    return 0;
}
