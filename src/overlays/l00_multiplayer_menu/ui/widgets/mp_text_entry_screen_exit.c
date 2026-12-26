#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_strcpy(s32, void *);
extern void mp_screen_close_widgets(void *);
extern void mp_screen_pop_layer(void *);
extern void mp_keyboard_clear(void *);

// Push this object's settings to its linked object at +0x268: call the method
// at +0x140 of the linked object's vtable, copy the bytes at +0x26C/+0x26D and
// words at +0x270/+0x274, run `mp_keyboard_clear`, copy the +0x28C text when
// +0x27C is 1, then run the two update calls.
void mp_text_entry_screen_exit(void *object) {
    ((void (**)(void *))(*(u8 **)(*(void **)((u8 *)object + 0x268) + 0x58) + 0x140))[0](*(void **)((u8 *)object + 0x268));
    {
        u8 value = *((u8 *)object + 0x26C);
        u8 *target = *(u8 **)((u8 *)object + 0x268);
        *(target + 0xA8) = value;
    }
    {
        u8 value = *((u8 *)object + 0x26D);
        u8 *target = *(u8 **)((u8 *)object + 0x268);
        *(target + 0xA9) = value;
    }
    *(s32 *)(*(u8 **)((u8 *)object + 0x268) + 0x250) = *(s32 *)((u8 *)object + 0x270);
    *(s32 *)(*(u8 **)((u8 *)object + 0x268) + 0x254) = *(s32 *)((u8 *)object + 0x274);
    mp_keyboard_clear(*(void **)((u8 *)object + 0x268));
    if (*(s32 *)((u8 *)object + 0x27C) == 1) libc_strcpy(*(s32 *)((u8 *)object + 0x288), (u8 *)object + 0x28C);
    mp_screen_close_widgets(object);
    mp_screen_pop_layer(object);
}
