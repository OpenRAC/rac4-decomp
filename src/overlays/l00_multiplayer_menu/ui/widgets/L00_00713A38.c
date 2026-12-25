/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    f32 f54;
    u8 pad58[0x85C - 0x58];
    s32 f85C;
    u8 text[0x100][0x100];
    u8 pad10860[0x10A60 - 0x10860];
    s32 f10A60;
    s32 f10A64;
    u8 pad10A68[0x10E90 - 0x10A68];
    s32 f10E90;
    f32 f10E94;
} Menu;

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_L00_005BD860(s32 arg0);
extern s32 func_L00_005BDC90(s32 arg0, s32 arg1, f32 arg2);
extern f32 D_002203EC;

// Stores up to 256 lines in the menu list, trimming and shortening each to fit.
s32 func_L00_00713A38(Menu *m, s32 count, char **strings) {
    s32 i;
    s32 len;
    s32 n;
    f32 width;

    m->f85C = count;
    if (count > 0x100) {
        m->f85C = 0x100;
    }
    for (i = 0; i < m->f85C; i++) {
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
        if (m->f50 != 0) {
            u8 *line;

            func_L00_005BD860(m->f10E90 == 2);
            line = m->text[i];
            n = libc_strlen(line);
            width = func_L00_005BDC90((s32)line, libc_strlen(line), m->f10E94) * (1.0f / D_002203EC);
            if (m->f54 < width) {
                do {
                    m->text[i][n - 1] = '.';
                    m->text[i][n] = '.';
                    m->text[i][n + 1] = '.';
                    m->text[i][n + 2] = 0;
                    n--;
                    width = func_L00_005BDC90((s32)line, libc_strlen(line), m->f10E94) * (1.0f / D_002203EC);
                } while (m->f54 < width);
            }
        }
    }
    if (m->f85C > 0) {
        m->f10A60 = 0;
    } else {
        m->f10A60 = -1;
    }
    m->f10A64 = m->f10A60;
    return m->f85C;
}
