/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u64 v; } __attribute__((packed)) Id;
typedef struct { char name[0x80]; Id address; s32 age; } DnsCacheEntry;
typedef struct { DnsCacheEntry e[8]; } Table;

extern char str_dnscache_cpp[];
extern s32 libc_strlen(const char *);
extern s32 libc_strncmp(const char *, const char *, u32);
extern s8 *string_to_lower(s8 *);
extern void *web_copy_string(void *, const void *, s32);
extern void assert_fail(char *, s32);

/* Puts a name and its id into a table of eight: marks the entry that has the name as new, or fills a free one or the oldest. */
void dns_cache_add_from_lookup(Table *table, const char *name, Id *id) {
    char buf[0x40];
    DnsCacheEntry *entry;
    DnsCacheEntry *found;
    DnsCacheEntry *oldest;
    DnsCacheEntry *unused;
    s32 i;
    s32 age;

    if (name == NULL || (u32)libc_strlen(name) >= 0x80) {
        assert_fail(str_dnscache_cpp, 0x57);
    }
    web_copy_string(buf, name, 0x41);
    buf[0x3F] = 0;
    unused = NULL;
    oldest = NULL;
    found = NULL;
    string_to_lower((s8 *)buf);
    for (i = 0; i < 8 && found == NULL; i++) {
        age = table->e[i].age;
        if (age == -1) {
            if (unused == NULL) {
                unused = &table->e[i];
            }
        } else {
            entry = &table->e[i];
            if (oldest == NULL || oldest->age < age) {
                oldest = entry;
            } else if (libc_strncmp(entry->name, buf, 0x40) == 0) {
                found = entry;
            }
        }
    }
    if (found != NULL) {
        found->age = 0;
    } else {
        if (unused != NULL) {
            found = unused;
        } else {
            found = oldest;
        }
        web_copy_string(found->name, buf, 0x81);
        found->address = *id;
        found->age = 0;
    }
}
