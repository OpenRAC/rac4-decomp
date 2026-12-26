#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);

/* copies a string into the object's buffer and counts its length */
void mp_text_entry_set_initial_text(u8 *object, char *value) {
    u8 *cursor = object + 0x28C;
    *(char **)(object + 0x288) = value;
    libc_strncpy((char *)cursor, value, 0xC8);
    *(s32 *)(object + 0x354) = 0;
    if (*cursor != 0) {
        do {
            cursor++;
            *(s32 *)(object + 0x354) += 1;
        } while (*cursor != 0);
    }
}
