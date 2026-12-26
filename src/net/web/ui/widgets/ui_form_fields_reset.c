/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
extern void ui_form_field_clear(void *);
extern void libc_memset(void *, s32, s32);
extern void ui_form_fields_init(void *);
/* tears down the five 8-byte slots of an object, clears it and hands it on */
void ui_form_fields_reset(u8 *a0) {
    u8 *p = a0;
    s32 i;
    for (i = 4; i != -1; i--) {
        ui_form_field_clear(p);
        p += 8;
    }
    libc_memset(a0, 0, 0x28);
    ui_form_fields_init(a0);
}
