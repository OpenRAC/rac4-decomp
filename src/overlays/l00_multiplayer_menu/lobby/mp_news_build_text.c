#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void libc_strcat(u8 *, u8 *);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_strncmp(char *, char *, s32);
extern char str_tip[];

// Clears the 0x2EE0-byte buffer at +0x2FBC and appends each listed entry's name that passes the checks and fits.
u8 *mp_news_build_text(u8 *object) {
    u8 *prev = 0;
    s32 i = 0;
    s32 count;
    u8 *list;
    u8 *entry;
    u8 *name;
    u8 *buf;

    libc_memset(object + 0x2FBC, 0, 0x2EE0);
    list = object + (*(s32 *)(object + 0x2F94) * 0xC + 0x2F9C);
    count = *(s32 *)(list + 4);
    if (count > 0) {
        do {
            entry = ((u8 **)*(u8 **)(list + 8))[i];
            if (prev == 0 || libc_strcmp(prev + 0x20, entry + 0x20) != 0) {
                name = entry + 0x20;
                if (libc_strncmp((char *)name, str_tip, 5) != 0) {
                    buf = object + 0x2FBC;
                    if ((u32)(libc_strlen(buf) + libc_strlen(name)) < 0x2EE0) {
                        libc_strcat(buf, name);
                    }
                }
                prev = entry;
            }
            i++;
        } while (i < count);
    }
    return object + 0x2FBC;
}
