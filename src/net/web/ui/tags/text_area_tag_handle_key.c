/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/net_text_layout.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    void *f0;
    u8 *f4;
} TextFields;

extern u8 text_area_newline_text[];
extern s32 libc_strlen(const char *);
extern s32 web_get_manager(void);
extern void web_manager_dispatch_event(void *, s32, s32);
extern void text_area_tag_scroll_to_cursor(NetTextContext *);
extern void text_area_tag_advance_cursor(NetTextContext *);
extern void text_area_tag_cursor_left(NetTextContext *);
extern void text_area_tag_cursor_right(NetTextContext *);
extern s32 utf8_delete_prev_char(u8 *, s32);
extern s32 utf8_delete_char(u8 *, s32);
extern s32 utf8_insert_bytes(u8 *, s32, u8 *, s32, s32);

/* Carries out an editing key of a text field: the four cursor moves, start, end, delete, enter and backspace. */
void text_area_tag_handle_key(NetTextContext *context, u8 key)
{
    TextFields *fields = (TextFields *)context->f80;
    u8 *typed = fields->f4;
    u8 newline[2];
    s32 length;

    __builtin_memcpy(newline, text_area_newline_text, 2);
    switch (key) {
    case 0x89:
        if (context->fD4 > 0) {
            context->fD4 = utf8_delete_prev_char(context->fB4, context->fD4);
            text_area_tag_relayout(context);
        }
        break;
    case 0x87:
        context->fD4 = utf8_delete_char(context->fB4, context->fD4);
        text_area_tag_relayout(context);
        break;
    case 0x83:
        text_area_tag_cursor_left(context);
        break;
    case 0x84:
        text_area_tag_cursor_right(context);
        break;
    case 0x81:
        text_area_tag_scroll_to_cursor(context);
        break;
    case 0x82:
        text_area_tag_advance_cursor(context);
        break;
    case 0x86:
        context->fD4 = context->fD8;
        context->fF4 = context->fF8;
        context->fF0 = context->fF8 - context->f100 + 1;
        if (context->fF0 < 0) {
            context->fF0 = 0;
        }
        text_area_tag_update_cursor(context, (s32)fields->f0);
        break;
    case 0x85:
        context->fD4 = 0;
        context->fF4 = 0;
        context->fF0 = 0;
        text_area_tag_update_cursor(context, (s32)fields->f0);
        break;
    case 0x88:
        web_manager_dispatch_event((void *)web_get_manager(), 10, (s32)context);
        if (context->fF4 < context->fBC - 1 && libc_strlen((char *)context->fB4) + 2 < context->fB8) {
            length = libc_strlen(newline);
            context->fD4 = utf8_insert_bytes(context->fB4, context->fB8, (u8 *)newline, length, context->fD4);
            context->fF4++;
            text_area_tag_relayout(context);
        }
        break;
    }
    *typed = 0;
}
