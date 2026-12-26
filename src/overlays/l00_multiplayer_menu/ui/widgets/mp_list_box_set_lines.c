/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x50];
    s32 shorten_lines;
    f32 max_width;
    u8 pad58[0x85C - 0x58];
    s32 line_count;
    u8 text[0x100][0x100];
    u8 pad10860[0x10A60 - 0x10860];
    s32 f10A60;
    s32 f10A64;
    u8 pad10A68[0x10E90 - 0x10A68];
    s32 f10E90;
    f32 f10E94;
} MpListBox;

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_L00_005BD860(s32 arg0);
extern s32 func_L00_005BDC90(s32 arg0, s32 arg1, f32 arg2);
extern f32 mp_layout_screen_width;

// Stores up to 256 lines in the menu list, trimming and shortening each to fit.
s32 mp_list_box_set_lines(MpListBox *m, s32 count, char **strings) {
    s32 i;
    s32 len;
    s32 n;
    f32 width;

    m->line_count = count;
    if (count > 0x100) {
        m->line_count = 0x100;
    }
    for (i = 0; i < m->line_count; i++) {
        if (strings[i] != 0) {
            libc_strncpy((char *)m->text[i], strings[i], 0x100);
            m->text[i][0xFF] = 0;
        } else {
            m->text[i][0] = 0;
        }
        len = libc_strlen(m->text[i]);
        if (len != 0) {
            len--;
            while (m->text[i][len] == ' ') {
                len--;
            }
            m->text[i][len + 1] = 0;
        }
        if (m->shorten_lines != 0) {
            u8 *line;

            func_L00_005BD860(m->f10E90 == 2);
            line = m->text[i];
            n = libc_strlen(line);
            width = func_L00_005BDC90((s32)line, libc_strlen(line), m->f10E94) * (1.0f / mp_layout_screen_width);
            if (m->max_width < width) {
                do {
                    m->text[i][n - 1] = '.';
                    m->text[i][n] = '.';
                    m->text[i][n + 1] = '.';
                    m->text[i][n + 2] = 0;
                    n--;
                    width = func_L00_005BDC90((s32)line, libc_strlen(line), m->f10E94) * (1.0f / mp_layout_screen_width);
                } while (m->max_width < width);
            }
        }
    }
    if (m->line_count > 0) {
        m->f10A60 = 0;
    } else {
        m->f10A60 = -1;
    }
    m->f10A64 = m->f10A60;
    return m->line_count;
}
