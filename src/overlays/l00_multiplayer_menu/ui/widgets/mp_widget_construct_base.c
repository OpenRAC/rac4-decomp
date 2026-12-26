/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_widget_vtable;

/* Initialise the object and hand it back. */
void *mp_widget_construct_base(void *arg0) {
    (*(void **)((u8 *)arg0 + 0x58)) = &mp_widget_vtable;
    (*(s32 *)((u8 *)arg0 + 0x0)) = -1;
    (*(s32 *)((u8 *)arg0 + 0xC)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x10)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x14)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x18)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x50)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x4C)) = 0;
    return arg0;
}
