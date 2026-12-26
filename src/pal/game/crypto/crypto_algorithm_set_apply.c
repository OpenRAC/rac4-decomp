/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[4];
    s32 f4;
    char _p8[4];
    s32 fC;
    char _p10[8];
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Info;

typedef struct {
    char _p0[0x14];
    char f14[0x14];
} Channel;

extern s32 entry_list_find(Channel *, Info **, s32);
extern s32 cipher_session_new(s32, void *, s32, s32, s32, s32, s32, s32);

/* Looks up the entry stored under `key` in the context and creates a cipher session from its
   fields; returns 0 when there is no such entry. */
s32 crypto_algorithm_set_apply(s32 key, Channel *context)
{
    Info *entry;

    if (entry_list_find(context, &entry, key) != 0) {
        return 0;
    }
    return cipher_session_new(0, context->f14, entry->f18, entry->f4, entry->f1C, entry->fC, entry->f20, entry->f24);
}
