/* cflags: @ee296 @eeas -Os -G0 */
#include "common.h"
#include "names/net.h"

typedef struct TextInputTag {
    u8 pad0[0xB0];
    struct {
        u8 pad0[0x7C];
        f32 (*f7C)(struct TextInputTag *, s32, s32);
    } *vtable;
    u8 padB4[4];
    char text[0x208];
    s32 cursor_position;
    u8 pad2C4[0x18];
    s32 window_start;
    s32 window_end;
    u8 pad2E4[0x200];
    f32 max_width;
} TextInputTag;

extern s32 utf8_next_char_offset(char *, s32);

/* Steps both ends of the search back for as long as the measure lies above the limit. */
void text_input_tag_scroll_window_to_fit(TextInputTag *voice) {
    f32 measure = voice->vtable->f7C(voice, voice->window_start, voice->cursor_position);

    while (measure > voice->max_width) {
        voice->window_start = utf8_next_char_offset(voice->text, voice->window_start);
        voice->window_end = utf8_next_char_offset(voice->text, voice->window_end);
        measure = voice->vtable->f7C(voice, voice->window_start, voice->cursor_position);
    }
}
