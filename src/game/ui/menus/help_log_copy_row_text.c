#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void mem_clear_even_range(void *, u32);
extern u32 libc_strlen(const char *);
extern void libc_strncpy(void *, const void *, u32);

/* Copies a string into a buffer without its trailing blanks; one that is too long is cut between two characters and gets three dots. */
void help_log_copy_row_text(u8 *text, u8 *out, u32 room) {
    u32 length;
    u32 limit = 0x30;
    u32 i;
    s32 last;
    s32 cut = 0;

    mem_clear_even_range(out, room);
    length = libc_strlen((char *)text);
    if (limit < room) {
        room = limit;
    }
    if (length < room) {
        room = length;
    } else {
        cut = 1;
        room -= 4;
        i = 0;
        while (i < room) {
            if (text[i] & 0x80) {
                if (i <= room - 2) {
                    i += 2;
                    continue;
                }
                break;
            }
            i++;
        }
        room = i;
    }
    last = room - 1;
    for (;;) {
        if (last != 0) {
            if (text[last] == ' ' && !(text[last - 1] & 0x80)) {
                last--;
                continue;
            }
            break;
        }
        if (text[0] == ' ') {
            last--;
            continue;
        }
        break;
    }
    libc_strncpy(out, text, last + 1);
    if (cut) {
        out[last + 1] = '.';
        out[last + 2] = '.';
        out[last + 3] = '.';
        out[last + 4] = 0;
    }
}
