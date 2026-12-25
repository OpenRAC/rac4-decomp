/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { u64 v; } __attribute__((packed)) Id;
typedef struct { char name[0x80]; Id f80; s32 f88; } Entry;
typedef struct { Entry e[8]; } Table;

extern char D_0019E460[];
extern s32 libc_strlen(const char *);
extern s32 libc_strncmp(const char *, const char *, u32);
extern s8 *string_to_lower(s8 *);
extern void *web_copy_string(void *, const void *, s32);
extern void assert_fail(char *, s32);

/* Puts a name and its id into a table of eight: marks the entry that has the name as new, or fills a free one or the oldest. */
void func_01F0808C(Table *table, const char *name, Id *id) {
    char buf[0x40];
    Entry *entry;
    Entry *found;
    Entry *oldest;
    Entry *unused;
    s32 i;
    s32 age;

    if (name == NULL || (u32)libc_strlen(name) >= 0x80) {
        assert_fail(D_0019E460, 0x1E);
    }
    web_copy_string(buf, name, 0x41);
    buf[0x3F] = 0;
    unused = NULL;
    oldest = NULL;
    found = NULL;
    string_to_lower((s8 *)buf);
    for (i = 0; i < 8 && found == NULL; i++) {
        age = table->e[i].f88;
        if (age == -1) {
            if (unused == NULL) {
                unused = &table->e[i];
            }
        } else {
            entry = &table->e[i];
            if (oldest == NULL || oldest->f88 < age) {
                oldest = entry;
            } else if (libc_strncmp(entry->name, buf, 0x40) == 0) {
                found = entry;
            }
        }
    }
    if (found != NULL) {
        found->f88 = 0;
    } else {
        if (unused != NULL) {
            found = unused;
        } else {
            found = oldest;
        }
        web_copy_string(found->name, buf, 0x81);
        found->f80 = *id;
        found->f88 = 0;
    }
}
