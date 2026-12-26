#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, s32);
extern s32 func_L00_006005B8(void *, void *, s32, s32, s32);
typedef struct {
    u8 pad0[6];
    u8 key;
    u8 flags;
    u8 b8;
    u8 pad9[0x47];
} KeyedEntry;
extern KeyedEntry D_3A0A50[];

/* Marks the table entries whose byte 6 equals key, collects them in a local list, and calls the follow-up when call_follow_up is set. */
s32 func_L01_005B6C08(void *arg0, s32 key, s32 call_follow_up, s32 arg3, s32 arg4, s32 arg5) {
    KeyedEntry *matches[3];
    KeyedEntry *entry;
    s32 i;

    libc_memset(matches, 0, 0xC);
    entry = D_3A0A50;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->b8 != 0 && key == entry->key) {
            matches[i] = entry;
            entry->flags |= 8;
        }
    }
    if (call_follow_up != 0) {
        func_L00_006005B8(arg0, matches, arg3, arg4, arg5);
    }
    return 1;
}
