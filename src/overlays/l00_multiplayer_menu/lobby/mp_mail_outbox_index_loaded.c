#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_mail_file_version;
extern void mp_mail_pool_free(u8 *arg0, u8 *arg1);
extern void *mp_mail_pool_get(void *arg0, u32 arg1);

typedef struct Type1 {
    s32 f0;
    s32 f4;
    void *f8;
    u32 fC;
} Type1;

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

typedef struct MpMailOutboxLoad {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 current_file_slot;
    s32 write_file_slot;
    s32 state;
    void *pool;
    u32 f24;
    u32 entry_count;
} MpMailOutboxLoad;

/* Completion callback for loading an index: if its version matches, rebuilds the entry pool from
   it, freeing entries without flags 0x140, and sets the next command state (4, 1 or 3). */
void mp_mail_outbox_index_loaded(s32 a0, s32 a1, s32 status, MpMailOutboxLoad *command) {
    Type2 *pool;
    Type2 *entry;
    u32 used_count;
    u32 i;
    s32 index;
    s32 s5;
    s32 flags;

    if (status == 0) {
        pool = (Type2 *)command->pool;
        if (pool->f0 == mp_mail_file_version) {
            used_count = pool->f8;
            i = 0;
            s5 = used_count;
            pool->fC = used_count;
            if (i < used_count) {
                index = used_count - 1;
                do {
                    entry = (Type2 *)mp_mail_pool_get(command->pool, index);
                    entry->f20 = s5;
                    flags = entry->f0 & 0x140;
                    entry->f18 = 0;
                    entry->f0 = flags;
                    if (flags == 0) {
                        mp_mail_pool_free((u8 *)command->pool, (u8 *)entry);
                        entry->f0 = 0;
                    } else if (i < used_count) {
                        used_count = i;
                    }
                    i += 1;
                    index -= 1;
                } while (i < s5);
            }
            command->entry_count = used_count;
            command->state = 4;
            command->write_file_slot = command->current_file_slot ^ 1;
        } else {
            command->state = 1;
            command->write_file_slot = command->current_file_slot;
        }
    } else {
        command->state = 3;
    }
    command->f24 = 0xFFFFFFFFU;
}
