#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f00;
    s32 f04;
    u8 text[0x50];
    char name[0x10];
} ChatLine;

typedef struct {
    u8 pad00[4];
    s32 f04;
    s32 f08;
    char name[0xF];
    u8 text[1];
} ChatMessage;

extern char *libc_strncpy(char *, const char *, u32);
extern void *libc_memset(void *, s32, u32);
extern void font_select(s32);
extern s32 font_string_width(char *, s32, f32);
extern s32 mp_menu_play_sound(s32);

extern s32 font_current;
extern f32 mp_layout_screen_width;
/* Weak: src/game/ui/gui/gui_set_reference_size.c defines `mp_chat_log_wrapped` in main; the weak definitions keep the retail gp-relative loads. */
u8 mp_chat_log_wrapped __attribute__((weak)) = 0;
/* The strong definition is in L00_00713CB0.c. */
s32 mp_chat_log_next __attribute__((weak)) = 0;
extern ChatLine mp_chat_log[];

// Word-wraps the message text into the ring of chat lines, one line per entry.
s32 mp_chat_log_append_wrapped(void *arg0, ChatMessage *msg)
{
    u8 *src = msg->text;
    u8 *dst;
    u8 *breakSrc = NULL;
    u8 *breakDst = NULL;
    s32 savedFont;
    s32 maxWidth;
    s32 len;
    s32 wide;
    s32 full;
    s32 width;

    libc_strncpy(mp_chat_log[mp_chat_log_next].name, msg->name, 0xE);
    savedFont = font_current;
    font_select(0);
    maxWidth = mp_layout_screen_width * 0.33f;
    dst = mp_chat_log[mp_chat_log_next].text;

    while (*src != 0) {
        wide = 0;
        *dst = *src;
        len = dst - mp_chat_log[mp_chat_log_next].text + 1;
        full = 0;
        if (len < 0x4F) {
            if (*src & 0x80) {
                src++;
                dst++;
                wide = 1;
                *dst = *src;
                len = dst - mp_chat_log[mp_chat_log_next].text + 1;
            }
        } else if (*src & 0x80) {
            full = 1;
            wide = 1;
        }
        if (*dst == ' ' && !wide) {
            breakSrc = src;
            breakDst = dst;
            len--;
        }
        width = font_string_width((char *)mp_chat_log[mp_chat_log_next].text, len, 1.0f);
        if (len == 0x50 || width >= maxWidth || full) {
            if (breakSrc != NULL) {
                src = breakSrc + 1;
                breakSrc = NULL;
            } else if (wide) {
                breakDst = dst - 1;
                src--;
            } else {
                breakDst = dst;
            }
            *breakDst = 0;
            mp_chat_log[mp_chat_log_next].f00 = msg->f04;
            mp_chat_log[mp_chat_log_next].f04 = msg->f08;
            mp_chat_log_next++;
            if (mp_chat_log_next == 0x40) {
                mp_chat_log_next = 0;
                mp_chat_log_wrapped = 1;
            }
            libc_memset(mp_chat_log[mp_chat_log_next].name, 0, 0xF);
            dst = mp_chat_log[mp_chat_log_next].text;
        } else {
            src++;
            dst++;
        }
    }

    if (dst != mp_chat_log[mp_chat_log_next].text) {
        *dst = 0;
        mp_chat_log[mp_chat_log_next].f00 = msg->f04;
        mp_chat_log[mp_chat_log_next].f04 = msg->f08;
        mp_chat_log_next++;
        if (mp_chat_log_next == 0x40) {
            mp_chat_log_next = 0;
            mp_chat_log_wrapped = 1;
        }
    }

    font_select(savedFont);
    mp_menu_play_sound(0xC4);
    return 2;
}
