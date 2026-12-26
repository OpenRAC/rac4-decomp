#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Field Field;
typedef struct {
    u8 pad00[0x34];
    void (*position)(Field *, f32 *, f32 *);
    void (*size)(Field *, f32 *, f32 *);
} Methods;

struct Field {
    u8 pad00[4];
    s32 state;
    u8 pad08[0xC];
    s32 title;
    char label[0x40];
    Methods *methods;
    s32 value;
    char text[0xCC];
    s32 titleItem, separator, prefix, cursor, suffix;
    u8 pad140[0x20];
    u8 editing;
    u8 edit[0xC8];
    u8 pad229[3];
    s32 length, index, timer, mode;
    u8 pad23C[4];
    u8 align;
    char left[0xC8];
    char current[2];
    char right[0xC8];
    u8 hidden;
    char masked[0xC8];
};

extern char mp_text_field_mask_char[], mp_text_field_char_format[], mp_text_field_cursor_text[], mp_text_field_cursor_off_text[];
extern void *libc_memset(void *, s32, u32);
extern s32 libc_strlen(const char *);
extern char *libc_strcat(char *, const char *);
extern char *libc_strncpy(char *, const char *, u32);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 gui_element_set_flags_level(s32, s32, s32);
extern u32 ui_color_pulse_mp(u32, u32, s32, s32, s32, s32);
extern s32 gui_element_set_text_level(s32, u32);
extern s32 gui_element_set_color_level(s32, u32);
extern s32 func_L00_0069E7A8(s32, s32);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern void gui_element_get_rect_level(s32, s32 *);
extern s32 gui_element_set_alignment_by_id_level(s32, s32, s32);

static inline u32 field_color(s32 state)
{
    if (state == 3) return 0x80808080;
    if (state == 4) return 0x80D6CBBE;
    if (state == 5) return ui_color_pulse_mp(0x80D6CBBE, 0x66A6BEFA, 37, 1, 0, 1);
    if (state == 6) return 0x66A6BEFA;
    return 0x80D6CBBE;
}

/* Refresh a text field, including masked values and the split editing cursor. */
void mp_text_field_update(Field *s)
{
    union { f32 f[4]; s32 i[4]; } bounds;
    f32 x, y, width, height;
    u32 color;
    s32 i, length;

    if (!s->state) return;
    if (s->hidden) {
        libc_memset(s->masked, 0, sizeof(s->masked));
        length = libc_strlen(s->text);
        for (i = 0; i < length; i++)
            libc_strcat(s->masked, mp_text_field_mask_char);
    }
    if (s->title || s->value) {
        if (s->state == 1) {
            if (s->title) gui_element_set_flags_level(s->title, 1, 0);
            if (s->value) gui_element_set_flags_level(s->value, 1, 0);
            return;
        }
        if (s->title) gui_element_set_flags_level(s->title, 1, 1);
        if (s->value) gui_element_set_flags_level(s->value, 1, 1);
        color = field_color(s->state);
        if (s->title) {
            gui_element_set_text_level(s->title, (u32)s->label);
            gui_element_set_color_level(s->title, color);
        }
        if (s->value) {
            if (!s->mode) {
                if (s->align) func_L00_0069E7A8(s->value, 1);
                else func_L00_0069E7A8(s->value, 0);
            }
            if (s->editing) gui_element_set_text_level(s->value, (u32)s->edit);
            else if (s->hidden) gui_element_set_text_level(s->value, (u32)s->masked);
            else gui_element_set_text_level(s->value, (u32)s->text);
            gui_element_set_color_level(s->value, color);
        }
        return;
    }
    if (s->titleItem == -1) return;
    if (s->state == 1) {
        gui_element_set_flags_level(s->titleItem, 1, 0);
        gui_element_set_flags_level(s->separator, 1, 0);
        gui_element_set_flags_level(s->prefix, 1, 0);
        gui_element_set_flags_level(s->cursor, 1, 0);
        gui_element_set_flags_level(s->suffix, 1, 0);
        return;
    }
    gui_element_set_flags_level(s->titleItem, 1, 1);
    gui_element_set_flags_level(s->separator, 1, 1);
    color = field_color(s->state);
    s->methods->position(s, &x, &y);
    s->methods->size(s, &width, &height);
    if (s->editing) {
        gui_element_set_text_level(s->titleItem, (u32)s->label);
        gui_element_set_position_mp_menu(s->titleItem, x, y);
        gui_element_set_color_level(s->titleItem, color);
        gui_element_get_rect_level(s->titleItem, bounds.i);
        x = bounds.f[2] + 0.005f;
        gui_element_set_position_mp_menu(s->separator, x, y);
        gui_element_get_rect_level(s->separator, bounds.i);
        x = bounds.f[2] + 0.005f;
        if (s->index > 0) {
            libc_strncpy(s->left, (char *)s->edit, s->index);
            s->left[s->index] = 0;
            s->methods->position(s, &x, &y);
            gui_element_set_text_level(s->prefix, (u32)s->left);
            gui_element_set_color_level(s->prefix, color);
            gui_element_set_flags_level(s->prefix, 1, 1);
            gui_element_get_rect_level(s->prefix, bounds.i);
            x = bounds.f[2];
        } else {
            gui_element_set_flags_level(s->prefix, 1, 0);
        }
        if (s->index >= 0) {
            if (s->edit[s->index] != ' ') {
                libc_sprintf(s->current, mp_text_field_char_format, s->edit[s->index]);
            } else {
                s->timer = (s->timer + 1) % 20;
                if (s->timer >= 10) libc_sprintf(s->current, mp_text_field_cursor_text);
                else libc_sprintf(s->current, mp_text_field_cursor_off_text);
            }
            gui_element_set_text_level(s->cursor, (u32)s->current);
            gui_element_set_position_mp_menu(s->cursor, x, y);
            gui_element_set_color_level(s->cursor, 0x80DDDDDD);
            gui_element_set_flags_level(s->cursor, 1, 1);
            gui_element_get_rect_level(s->cursor, bounds.i);
            x = bounds.f[2];
        } else {
            gui_element_set_flags_level(s->cursor, 1, 0);
        }
        if (s->index < s->length - 1) {
            if (s->index >= 0) {
                libc_strncpy(s->right, (char *)&s->edit[s->index + 1], s->length - s->index - 1);
                s->right[s->length - s->index - 1] = 0;
            } else {
                libc_strcpy(s->right, (char *)s->edit);
            }
            gui_element_set_text_level(s->suffix, (u32)s->right);
            gui_element_set_position_mp_menu(s->suffix, x, y);
            gui_element_set_color_level(s->suffix, color);
            gui_element_set_flags_level(s->suffix, 1, 1);
        } else {
            gui_element_set_flags_level(s->suffix, 1, 0);
        }
    } else {
        gui_element_set_flags_level(s->prefix, 1, 1);
        gui_element_set_flags_level(s->cursor, 1, 0);
        gui_element_set_flags_level(s->suffix, 1, 0);
        gui_element_set_text_level(s->titleItem, (u32)s->label);
        gui_element_set_position_mp_menu(s->titleItem, x, y);
        gui_element_set_color_level(s->titleItem, color);
        gui_element_get_rect_level(s->titleItem, bounds.i);
        x = bounds.f[2] + 0.005f;
        gui_element_set_position_mp_menu(s->separator, x, y);
        gui_element_set_color_level(s->separator, color);
        if (s->mode) {
            s->methods->position(s, &x, &y);
        } else {
            if (!s->align) func_L00_0069E7A8(s->prefix, 0);
            gui_element_set_alignment_by_id_level(s->prefix, 2, 3);
        }
        if (s->hidden) gui_element_set_text_level(s->prefix, (u32)s->masked);
        else gui_element_set_text_level(s->prefix, (u32)s->text);
        gui_element_set_color_level(s->prefix, color);
    }
}
