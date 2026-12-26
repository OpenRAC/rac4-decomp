/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -falign-jumps=1 */
#include "pal/net_text_layout.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Keyboard Keyboard;
typedef struct KeyboardVtable KeyboardVtable;

struct KeyboardVtable {
    char _p0[0x24];
    s32 (*fn24)(Keyboard *);
    char _p28[0x18];
    void (*fn40)(Keyboard *);
};

struct Keyboard {
    u8 f0;
    char _p1[0xD7];
    KeyboardVtable *vtable;
};

extern u32 libc_strlen(const char *);
extern void text_area_tag_handle_key(NetTextContext *, u8);
extern s32 utf8_insert_bytes(u8 *, s32, u8 *, s32, s32);

/* Applies the on-screen keyboard's input to a text area: a control key is handled by
   `text_area_tag_handle_key`, otherwise the last typed character is inserted at the cursor if there is room. */
void text_area_tag_on_keyboard_input(NetTextContext *tag, Keyboard *keyboard) {
    u8 buf[2];
    s32 len;
    s32 v1;
    u8 *entered;
    u8 control_key;
    KeyboardVtable *vt;
    s32 v;

    vt = keyboard->vtable;
    entered = (u8 *)vt->fn24(keyboard);
    len = libc_strlen((const char *)entered);
    v1 = libc_strlen((const char *)tag->fB4);
    if (len > 0)
        buf[0] = entered[len - 1];
    else
        buf[0] = 0;
    buf[1] = 0;
    control_key = keyboard->f0;
    if (control_key != 0) {
        text_area_tag_handle_key(tag, control_key);
    } else if (len > 0 && v1 < tag->fB8 - 1 && tag->fF4 < tag->fBC) {
        v = libc_strlen((const char *)buf);
        tag->fD4 = utf8_insert_bytes(tag->fB4, tag->fB8, buf, v, tag->fD4);
        text_area_tag_relayout(tag);
        text_area_tag_update_cursor(tag, (s32)tag->f80->f0);
    }
    vt = keyboard->vtable;
    vt->fn40(keyboard);
}
