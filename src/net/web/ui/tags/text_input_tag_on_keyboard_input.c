/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct KeyboardVtable KeyboardVtable;
typedef struct TextInputTag TextInputTag;
typedef struct Keyboard Keyboard;

struct KeyboardVtable {
    u8 pad0[0x24];
    s8 *(*get_text)(Keyboard *);
    u8 pad1[0x40 - 0x28];
    void (*unk40)(Keyboard *);
};

struct TextInputTag {
    u8 pad0[0xB8];
    u8 buf[0x208];
    s32 cursor_position;
    u8 pad1[0x14];
    s32 max_length;
    s32 window_start;
    s32 window_end;
};

struct Keyboard {
    u8 control_key;
    u8 pad0[0xD7];
    KeyboardVtable *vtbl;
};

extern s32 libc_strlen(u8 *);
extern s32 text_input_tag_handle_key();
extern void text_input_tag_scroll_window_to_fit(TextInputTag *);
extern s32 utf8_insert_bytes(s8 *, s32, s8 *, s32, s32);
extern s32 utf8_count_multibyte_chars(s8 *, s32);

/* Applies the on-screen keyboard's input to a text input: a control key is handled by
   `text_input_tag_handle_key`, otherwise the typed text is inserted at the cursor if the length limits allow. */
void text_input_tag_on_keyboard_input(TextInputTag *tag, Keyboard *keyboard) {
    u8 *value;
    KeyboardVtable *vtbl;
    s8 *entered;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s3_2;
    s32 temp_v0_2;
    s32 temp_a0;
    u8 temp_a1;

    value = (u8 *)tag + 0xB8;
    vtbl = keyboard->vtbl;
    entered = vtbl->get_text(keyboard);
    temp_s3 = libc_strlen((u8 *)entered);
    temp_s4 = libc_strlen(value);
    temp_a1 = keyboard->control_key;
    if (temp_a1 != 0) {
        text_input_tag_handle_key(tag, temp_a1);
        return;
    }
    if ((temp_s3 > 0) && (*entered != 0) &&
        ((u32)(temp_s4 + libc_strlen((u8 *)entered)) < 0x201U) &&
        (utf8_count_multibyte_chars((s8 *)value, libc_strlen(value)) < tag->max_length)) {
        temp_s3_2 = tag->cursor_position;
        temp_v0_2 = utf8_insert_bytes((s8 *)value, 0x200, entered,
                                  libc_strlen((u8 *)entered), tag->cursor_position);
        temp_a0 = tag->window_end;
        tag->cursor_position = temp_v0_2;
        if (temp_a0 < temp_v0_2) {
            tag->window_end = temp_v0_2;
        } else {
            tag->window_end = temp_a0 + (temp_v0_2 - temp_s3_2);
        }
        text_input_tag_scroll_window_to_fit(tag);
    }
    vtbl = keyboard->vtbl;
    vtbl->unk40(keyboard);
}
