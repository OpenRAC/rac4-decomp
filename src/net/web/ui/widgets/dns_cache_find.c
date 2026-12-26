/* cflags: @ee296 -Os -G0 -fno-strength-reduce -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strncmp(char *, char *, s32);
extern s8 *string_to_lower(s8 *arg0);
extern void *web_copy_string(void *, const void *, s32);

typedef struct {
    u64 v;
} __attribute__((packed)) U64P;

/* Finds the first of 8 entries whose name matches, copies its 8-byte id out and clears its flag. */
s32 dns_cache_find(char *entries, const void *name, U64P *out_id) {
    s8 buf[0x40];
    s32 i;
    s32 off;
    s32 found;
    char *p;
    char *e;
    s32 *flag;

    found = 0;
    i = 0;
    off = 0;
    p = entries;
    web_copy_string(buf, name, 0x41);
    buf[0x3F] = 0;
    string_to_lower(buf);
    do {
        e = (char *)((s32)off + (s32)entries);
        flag = (s32 *)(e + 0x88);
        off += 0x8C;
        if (*flag >= 0) {
            if (libc_strncmp(p, (char *)buf, 0x80) == 0) {
                *out_id = *(U64P *)(p + 0x80);
                found = 1;
                *flag = 0;
            }
        }
        i++;
        p += 0x8C;
    } while (i < 8 && found == 0);
    return found;
}
