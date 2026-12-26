#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern const u8 libc_ctype_table[];
extern const char D_0021E240[];
extern s32 libc_strncmp(const char *left, const char *right, u32 count);
extern u32 libc_strlen(const char *string);

void disc_path_uppercase_name(char *path) {
    if (libc_strncmp(D_0021E240, path, 7) == 0) {
        u32 i = 7;
        char *cursor = path + i;
        for (; i < libc_strlen(path); i++) {
            s32 c = (u8)*cursor;
            s32 upper = c - 0x20;
            if (!(libc_ctype_table[c] & 2)) {
                upper = c;
            }
            *cursor = upper;
            cursor++;
        }
    }
}
