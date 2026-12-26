#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 libc_strlen(const char *);
extern s32 libc_sscanf(void *, const char *, ...);
extern char *libc_strncpy(char *, const char *, u32);
extern const char mp_profile_login_id_scan_format[];
extern s32 *level_patch_table;

/* Read the leading identifier and copy the text after its first space. */
s32 mp_profile_parse_saved_login(void *unused, char *line, char *text, u32 capacity)
{
    s32 identifier;
    s32 result = 0;

    if (line && libc_strlen(line)) {
        if (libc_sscanf(line, mp_profile_login_id_scan_format, &identifier) == 1) {
            const unsigned char *suffix = (const unsigned char *)line;

            if (*suffix++ != ' ') {
                do {
                } while (*suffix++ != ' ');
            }
            libc_strncpy(text, (const char *)suffix, capacity);
            text[capacity - 1] = '\0';
            result = identifier != level_patch_table[2];
        }
    }

    return result;
}
