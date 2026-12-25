#include "common.h"
#include "names/core.h"
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 func_0011D9A8(void *, const char *, ...);
extern u8 D_002215F0[];
extern void *D_0021DD70;
/* Parses a saved login string: reads a leading number and copies the text after the first space
   into the output buffer. Returns 1 when the number differs from the word at D_0021DD70 + 8. */
s32 func_L00_00755B60(s32 unused0, u8 *record, s32 name_out, s32 name_size) {
    s32 result = 0;
    u32 record_id;
    u8 *p;
    (void)unused0;
    if (record != 0 && libc_strlen(record) != 0) {
        if (func_0011D9A8(record, (const char *)D_002215F0, &record_id) == 1) {
            p = record;
            if (*p++ != 0x20) { do { } while (*p++ != 0x20); }
            libc_strncpy((char *)name_out, (char *)p, name_size);
            *((u8 *)(name_size + name_out - 1)) = 0;
            result = record_id != *(u32 *)((u8 *)D_0021DD70 + 8);
        }
    }
    return result;
}
