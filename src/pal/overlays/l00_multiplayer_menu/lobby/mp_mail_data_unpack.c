#include "common.h"
#include "core_string.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern char *libc_strcpy(char *dst, const char *src);

/* Splits five packed strings at arg0+4 and copies the last four into 0x18-byte slots. */
void mp_mail_data_unpack(u8 *arg0)
{
    char *ptrs[5];
    char *cursor = (char *)arg0 + 4;
    s32 i;
    char **rev;

    for (i = 0; i < 5; i++) {
        ptrs[i] = cursor;
        cursor += libc_strlen(cursor) + 1;
    }

    /* Leave the first string in place. Copy backwards to avoid overwriting later inputs. */
    --i;
    rev = &ptrs[i + 1];
    while (i > 0) {
        char *dst = i > 4 ? NULL : (char *)arg0 + 4 + i * 0x18;
        char *src = *--rev;

        --i;
        libc_strcpy(dst, src);
    }
}
