#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_mail_file_version;
extern void mp_mail_pool_free(u8 *arg0, u8 *arg1);
extern void *mp_mail_pool_get(void *arg0, u32 arg1);

typedef struct MpMailInboxLoad {
    s32 f0;
    s32 state;
    void *pool;
    u32 fC;
} MpMailInboxLoad;

typedef struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Type2;

/* Completion callback for loading the second entry pool: on a version match keeps entries with
   flags 0x921 and frees the rest, then sets the state to 4; 1 or 3 on failure. */
void mp_mail_inbox_index_loaded(s32 a0, s32 a1, s32 status, MpMailInboxLoad *command) {
    Type2 *pool;
    Type2 *entry;
    u32 count;
    u32 i;
    s32 index;
    s32 flags;

    if (status == 0) {
        pool = (Type2 *)command->pool;
        if (pool->f0 == mp_mail_file_version) {
            count = pool->f8;
            i = 0;
            pool->fC = count;
            if (i < count) {
                index = count - 1;
                do {
                    entry = (Type2 *)mp_mail_pool_get(command->pool, index);
                    entry->f20 = count;
                    flags = entry->f0 & 0x921;
                    entry->f18 = 0;
                    entry->f0 = flags;
                    if (flags == 0) {
                        mp_mail_pool_free((u8 *)command->pool, (u8 *)entry);
                        entry->f0 = 0;
                    } else {
                        entry->f14 = 0xED000;
                    }
                    i += 1;
                    index -= 1;
                } while (i < count);
            }
            command->state = 4;
        } else {
            command->state = 1;
        }
    } else {
        command->state = 3;
    }
    command->fC = 0xFFFFFFFFU;
}
