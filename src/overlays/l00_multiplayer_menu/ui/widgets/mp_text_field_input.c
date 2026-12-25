/* C adapted from the rac3 decomp. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x60];
    u8 name[0xC8];
    s32 max;
    u8 pad12C[0x140 - 0x12C];
    u8 bits[0x20];
    u8 active;
    u8 text[0xCB];
    s32 len;
    s32 cur;
} Editor;

extern void libc_strcpy(void *, void *);
extern s32 libc_strlen(void *);
extern void libc_strncpy(void *, void *, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Handles pad input for on-screen text entry: cross toggles editing, left and right move the
   cursor, up and down cycle allowed characters, L1 toggles case and R1 jumps to a digit. */
s32 mp_text_field_input(Editor *field, s32 key) {
    s32 c4;
    s32 c3;
    s32 j;
    s32 cur;
    u8 c;
    u8 start1;
    u8 start2;
    s32 ret;

    ret = 0;
    if (key == 7) {
        field->active ^= 1;
        if (field->active != 0) {
            libc_strcpy(field->text, field->name);
            field->len = libc_strlen(field->text);
            field->cur = field->len - 1;
            if (field->cur < 0) {
                field->len = 1;
                field->cur = 0;
                field->text[0] = 'A';
            }
        } else {
            while (field->text[field->len - 1] == ' ') {
                field->text[field->len - 1] = 0;
                field->len--;
                if (field->len == 0) {
                    break;
                }
            }
            if (field->len > 0) {
                libc_strncpy(field->name, field->text, field->len);
            }
            field->name[field->len] = 0;
        }
        ret = 1;
    } else if (key == 5) {
        if (field->active == 1) {
            field->active = 0;
            ret = 1;
        }
    } else if (field->active != 0) {
        if (key == 4) {
            if (field->cur < field->max - 1) {
                if (field->cur < field->max - 2) {
                    for (j = field->max - 1; field->cur < j; j--) {
                        field->text[j] = field->text[j - 1];
                    }
                    if (field->len < field->max) {
                        field->len = field->len + 1;
                    }
                }
                c4 = field->cur;
                field->cur = c4 + 1;
                if (field->cur == 0) {
                    field->text[0] = 'A';
                } else {
                    field->text[field->cur] = field->text[c4];
                }
                if (field->len - 1 < field->cur) {
                    field->len = field->cur + 1;
                }
            }
        } else if (key == 3) {
            c3 = field->cur;
            if (c3 < 0) {
                goto done;
            }
            if (c3 < field->len - 1) {
                if (c3 > 0) {
                    libc_memcpy((u8 *)(c3 + (s32)field + 0x160), (u8 *)(c3 + (s32)field + 0x161), field->max - c3);
                    field->cur = field->cur - 1;
                    field->len = field->len - 1;
                } else {
                    libc_memcpy(&field->text[0], &field->text[1], field->max - 1);
                    field->len = field->len - 1;
                }
            } else {
                field->len = field->len - 1;
                field->cur = c3 - 1;
            }
        }
        cur = field->cur;
        if (field->cur >= 0) {
            if (key == 1) {
                c = field->text[cur];
                start1 = c;
                do {
                    if (c < 0xFF) {
                        c++;
                    } else {
                        c = 0;
                    }
                    if ((field->bits[c >> 3] >> (c & 7)) & 1) {
                        break;
                    }
                } while (c != start1);
                field->text[field->cur] = c;
            } else if (key == 2) {
                c = field->text[cur];
                start2 = c;
                do {
                    if (c != 0) {
                        c--;
                    } else {
                        c = 0xFF;
                    }
                    if ((field->bits[c >> 3] >> (c & 7)) & 1) {
                        break;
                    }
                } while (c != start2);
                field->text[field->cur] = c;
            } else if (key == 11) {
                if (field->text[cur] >= 'A' && field->text[cur] <= 'Z') {
                    field->text[field->cur] = field->text[cur] + 0x20;
                } else if (field->text[cur] >= 'a' && field->text[cur] <= 'z') {
                    field->text[field->cur] = field->text[cur] - 0x20;
                } else {
                    field->text[cur] = 'A';
                }
            } else if (key == 14) {
                if (field->text[cur] < '0' || field->text[cur] > '9') {
                    field->text[cur] = '0';
                }
            }
        }
done:
        ret = 1;
    }
    return ret;
}
