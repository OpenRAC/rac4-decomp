#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sscanf(void *, const char *, ...);
extern u8 mp_profile_login_id_scan_format[];
extern void *level_patch_table;
/* Parses a saved login string: reads a leading number and copies the text after the first space
   into the output buffer. Returns 1 when the number differs from the word at `level_patch_table` + 8. */
s32 mp_profile_parse_saved_login(s32 unused0, u8 *record, s32 name_out, s32 name_size) {
    s32 result = 0;
    u32 record_id;
    u8 *p;
    (void)unused0;
    if (record != 0 && libc_strlen(record) != 0) {
        if (libc_sscanf(record, (const char *)mp_profile_login_id_scan_format, &record_id) == 1) {
            p = record;
            if (*p++ != 0x20) { do { } while (*p++ != 0x20); }
            libc_strncpy((char *)name_out, (char *)p, name_size);
            *((u8 *)(name_size + name_out - 1)) = 0;
            result = record_id != *(u32 *)((u8 *)level_patch_table + 8);
        }
    }
    return result;
}
